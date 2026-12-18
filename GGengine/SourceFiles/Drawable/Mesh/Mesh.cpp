#include "Mesh.h"
#include "VertexBuffer.h"
#include "IndexBuffer.h"
#include "VertexShader.h"
#include "PixelShader.h"
#include "InputLayout.h"
#include "Topology.h"
#include "TransformCbuf.h"
#include "Texture.h"
#include "RasterizerState.h"
#include "ConstantBuffer.h"

#include <fstream>
#include <sstream>
#include <unordered_map>
#include <stdexcept>
#include <array>
#include <filesystem>

namespace
{
    struct MeshVertex
    {
        float position[3];
        float texcoord[2];
        float normal[3];
    };

    struct ParsedMaterialBatch
    {
        std::string name;
        std::vector<unsigned int> indices;
    };

    int ResolveIndex(int index, std::size_t count)
    {
        if (index > 0)
            return index - 1;
        if (index < 0)
            return static_cast<int>(count) + index;
        return -1;
    }

    void ParseFaceToken(const std::string& token, int& positionIndex,
                        int& texcoordIndex, int& normalIndex)
    {
        positionIndex = 0;
        texcoordIndex = 0;
        normalIndex = 0;

        std::size_t firstSlash = token.find('/');
        std::size_t secondSlash = token.find('/', firstSlash == std::string::npos ? 0 : firstSlash + 1);

        positionIndex = std::stoi(token.substr(0, firstSlash));
        if (firstSlash != std::string::npos && firstSlash + 1 < token.size() && token[firstSlash + 1] != '/')
            texcoordIndex = std::stoi(token.substr(firstSlash + 1, secondSlash - firstSlash - 1));
        if (secondSlash != std::string::npos && secondSlash + 1 < token.size())
            normalIndex = std::stoi(token.substr(secondSlash + 1));
    }
}

namespace GGengine
{
    Mesh::Mesh(Graphics& graphics, const std::wstring& path)
        : Mesh(graphics, path, L"", D3D11_CULL_BACK, MeshLightData{{0.0f, 1.0f, 0.0f, 1.0f}, {1.0f, 1.0f, 1.0f, 0.0f}})
    {
    }

    Mesh::Mesh(Graphics& graphics, const std::wstring& path, const std::wstring& texturePath)
        : Mesh(graphics, path, texturePath, D3D11_CULL_BACK, MeshLightData{{0.0f, 1.0f, 0.0f, 1.0f}, {1.0f, 1.0f, 1.0f, 0.0f}})
    {
    }

    Mesh::Mesh(Graphics& graphics, const std::wstring& path, const std::wstring& texturePath,
              D3D11_CULL_MODE cullMode)
        : Mesh(graphics, path, texturePath, cullMode, MeshLightData{{0.0f, 1.0f, 0.0f, 1.0f}, {1.0f, 1.0f, 1.0f, 0.0f}})
    {
    }

    Mesh::Mesh(Graphics& graphics, const std::wstring& path, const std::wstring& texturePath,
              const MeshLightData& light)
        : Mesh(graphics, path, texturePath, D3D11_CULL_BACK, light)
    {
    }

    Mesh::Mesh(Graphics& graphics, const std::wstring& path, const std::wstring& texturePath,
              D3D11_CULL_MODE cullMode, const MeshLightData& light)
    {
        std::filesystem::path meshPath(path);
        if (!meshPath.is_absolute())
        {
            wchar_t exePath[MAX_PATH] = {};
            GetModuleFileNameW(nullptr, exePath, MAX_PATH);
            meshPath = std::filesystem::path(exePath).parent_path() / meshPath;
        }

        std::ifstream input(meshPath);
        if (!input)
            throw std::runtime_error("Failed to open OBJ mesh: " + meshPath.string());

        std::vector<std::array<float, 3>> positions;
        std::vector<std::array<float, 2>> texcoords;
        std::vector<std::array<float, 3>> normals;
        std::vector<MeshVertex> vertices;
        std::vector<ParsedMaterialBatch> materialBatches;
        std::unordered_map<std::string, unsigned int> vertexLookup;
        std::unordered_map<std::string, std::size_t> batchLookup;
        std::unordered_map<std::string, std::filesystem::path> materialTextures;
        std::string activeMaterial;

        auto getMaterialBatch = [&]() -> ParsedMaterialBatch&
        {
            auto found = batchLookup.find(activeMaterial);
            if (found != batchLookup.end())
                return materialBatches[found->second];

            const std::size_t batchIndex = materialBatches.size();
            batchLookup.emplace(activeMaterial, batchIndex);
            materialBatches.push_back({activeMaterial, {}});
            return materialBatches.back();
        };

        std::string line;
        while (std::getline(input, line))
        {
            std::istringstream stream(line);
            std::string type;
            stream >> type;

            if (type == "mtllib")
            {
                std::string libraryName;
                while (stream >> libraryName)
                {
                    const std::filesystem::path libraryPath = meshPath.parent_path() / libraryName;
                    std::ifstream materialInput(libraryPath);
                    if (!materialInput)
                    {
                        throw std::runtime_error("Failed to open OBJ material library: " + libraryPath.string());
                    }
                    
                    std::string materialName;
                    std::string materialLine;
                    while (std::getline(materialInput, materialLine))
                    {
                        std::istringstream materialStream(materialLine);
                        std::string materialCommand;
                        materialStream >> materialCommand;
                        if (materialCommand == "newmtl")
                        {
                            materialStream >> materialName;
                        }
                        else if (materialCommand == "map_Kd" && !materialName.empty())
                        {
                            std::string textureName;
                            materialStream >> textureName;
                            if (!textureName.empty())
                            {
                                std::filesystem::path materialTexturePath(textureName);
                                if (materialTexturePath.is_relative())
                                    materialTexturePath = libraryPath.parent_path() / materialTexturePath;
                                materialTextures[materialName] = std::move(materialTexturePath);
                            }
                        }
                    }
                }
            }
            else if (type == "usemtl")
            {
                stream >> activeMaterial;
            }
            else if (type == "v")
            {
                std::array<float, 3> value{};
                stream >> value[0] >> value[1] >> value[2];
                positions.push_back(value);
            }
            else if (type == "vt")
            {
                std::array<float, 2> value{};
                stream >> value[0] >> value[1];
                texcoords.push_back(value);
            }
            else if (type == "vn")
            {
                std::array<float, 3> value{};
                stream >> value[0] >> value[1] >> value[2];
                normals.push_back(value);
            }
            else if (type == "f")
            {
                std::vector<std::array<int, 3>> face;
                std::string token;
                while (stream >> token)
                {
                    int positionIndex = 0;
                    int texcoordIndex = 0;
                    int normalIndex = 0;
                    ParseFaceToken(token, positionIndex, texcoordIndex, normalIndex);
                    face.push_back({positionIndex, texcoordIndex, normalIndex});
                }

                for (std::size_t i = 1; i + 1 < face.size(); ++i)
                {
                    const std::array<const std::array<int, 3>*, 3> triangle = {&face[0], &face[i], &face[i + 1]};

                    for (const auto* corner : triangle)
                    {
                        int positionIndex = ResolveIndex((*corner)[0], positions.size());
                        int texcoordIndex = ResolveIndex((*corner)[1], texcoords.size());
                        int normalIndex = ResolveIndex((*corner)[2], normals.size());

                        std::string key = std::to_string(positionIndex) + "/" +
                                          std::to_string(texcoordIndex) + "/" +
                                          std::to_string(normalIndex);
                        auto existing = vertexLookup.find(key);
                        auto& batch = getMaterialBatch();
                        if (existing != vertexLookup.end())
                        {
                            batch.indices.push_back(existing->second);
                            continue;
                        }

                        MeshVertex vertex{};
                        if (positionIndex >= 0)
                        {
                            vertex.position[0] = positions[positionIndex][0];
                            vertex.position[1] = positions[positionIndex][1];
                            vertex.position[2] = positions[positionIndex][2];
                        }
                        if (texcoordIndex >= 0)
                        {
                            vertex.texcoord[0] = texcoords[texcoordIndex][0];
                            vertex.texcoord[1] = activeMaterial == "Barrel"
                                                     ? 1.0f - texcoords[texcoordIndex][1]
                                                     : texcoords[texcoordIndex][1];
                            // vertex.texcoord[1] = texcoords[texcoordIndex][1]; // was this before 
                            // so basically if barrel true then 1.0f - texcoord[1], otherwise keep it as is.

                        }
                        if (normalIndex >= 0)
                        {
                            vertex.normal[0] = normals[normalIndex][0];
                            vertex.normal[1] = normals[normalIndex][1];
                            vertex.normal[2] = normals[normalIndex][2];
                        }

                        unsigned int vertexIndex = static_cast<unsigned int>(vertices.size());
                        vertices.push_back(vertex);
                        vertexLookup.emplace(key, vertexIndex);
                        batch.indices.push_back(vertexIndex);
                    }
                }
            }
        }

        bool hasTriangles = false;
        for (const auto& batch : materialBatches)
            hasTriangles = hasTriangles || !batch.indices.empty();
        if (vertices.empty() || !hasTriangles)
            throw std::runtime_error("OBJ mesh contains no renderable triangles: " + meshPath.string());

        DirectX::XMVECTOR minimum = DirectX::XMVectorSet(
            vertices.front().position[0], vertices.front().position[1], vertices.front().position[2], 0.0f);
        DirectX::XMVECTOR maximum = minimum;
        for (const auto& vertex : vertices)
        {
            const DirectX::XMVECTOR position = DirectX::XMVectorSet(
                vertex.position[0], vertex.position[1], vertex.position[2], 0.0f);
            minimum = DirectX::XMVectorMin(minimum, position);
            maximum = DirectX::XMVectorMax(maximum, position);
        }
        DirectX::XMStoreFloat3(&m_localBounds.center,
                               DirectX::XMVectorScale(DirectX::XMVectorAdd(minimum, maximum), 0.5f));
        DirectX::XMStoreFloat3(&m_localBounds.halfSize,
                               DirectX::XMVectorScale(DirectX::XMVectorSubtract(maximum, minimum), 0.5f));

        AddBind(std::make_unique<VertexBuffer>(graphics, vertices));

        bool hasTextures = !texturePath.empty();
        for (const auto& batch : materialBatches)
            hasTextures = hasTextures || materialTextures.find(batch.name) != materialTextures.end();

        auto pvs = std::make_unique<VertexShader>(graphics, L"/Shaders/MeshVertexShader.cso");
        auto pvsbc = pvs->GetBytecode();
        AddBind(std::move(pvs));
        if (hasTextures)
            AddBind(std::make_unique<PixelShader>(graphics, L"/Shaders/MeshPixelShader.cso"));
        else
            AddBind(std::make_unique<PixelShader>(graphics, L"/Shaders/MeshUntexturedPixelShader.cso"));

        const std::vector<D3D11_INPUT_ELEMENT_DESC> layout =
        {
            {"Position", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0},
            {"Texcoord", 0, DXGI_FORMAT_R32G32_FLOAT, 0, 12, D3D11_INPUT_PER_VERTEX_DATA, 0},
            {"Normal", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 20, D3D11_INPUT_PER_VERTEX_DATA, 0}
        };

        AddBind(std::make_unique<InputLayout>(graphics, layout, pvsbc.Get()));
        AddBind(std::make_unique<Topology>(graphics, D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST));
        AddBind(std::make_unique<RasterizerState>(graphics, cullMode));
        m_wireframeRasterizerState = std::make_unique<RasterizerState>(graphics, cullMode, D3D11_FILL_WIREFRAME);
        m_wireframePixelShader = std::make_unique<PixelShader>(graphics, L"/Shaders/MeshWireframePixelShader.cso");
        AddBind(std::make_unique<PixelConstantBuffer<MeshLightData>>(graphics, light, 1u));
        AddBind(std::make_unique<TransformCbuf>(graphics, *this));

        for (const auto& parsedBatch : materialBatches)
        {
            if (parsedBatch.indices.empty())
                continue;

            MaterialBatch batch;
            batch.indexCount = static_cast<UINT>(parsedBatch.indices.size());
            batch.indexBuffer = std::make_unique<IndexBuffer>(graphics, parsedBatch.indices);

            auto materialTexture = materialTextures.find(parsedBatch.name);
            if (materialTexture != materialTextures.end())
            {
                batch.texture = std::make_unique<Texture>(graphics, materialTexture->second.wstring());
            }
            else if (!texturePath.empty())
            {
                batch.texture = std::make_unique<Texture>(graphics, texturePath);
            }
            else if (hasTextures)
            {
                throw std::runtime_error("No diffuse texture specified for OBJ material: " + parsedBatch.name);
            }

            m_materialBatches.push_back(std::move(batch));
        }
    }

    VOID Mesh::Draw(Graphics& graphics) const noexcept
    {
        BindAll(graphics);
        for (const auto& batch : m_materialBatches)
        {
            batch.indexBuffer->Bind(graphics);
            if (batch.texture)
                batch.texture->Bind(graphics);
            graphics.DrawIndexed(batch.indexCount);
        }
    }

    void Mesh::DrawWireframe(Graphics& graphics) const noexcept
    {
        BindAll(graphics);
        m_wireframeRasterizerState->Bind(graphics);
        m_wireframePixelShader->Bind(graphics);
        for (const auto& batch : m_materialBatches)
        {
            batch.indexBuffer->Bind(graphics);
            graphics.DrawIndexed(batch.indexCount);
        }
        BindAll(graphics);
    }

    void Mesh::SetTransform(const DirectX::XMFLOAT3& position,
                            const DirectX::XMFLOAT3& rotation,
                            const DirectX::XMFLOAT3& scale) noexcept
    {
        m_position = position;
        m_rotation = rotation;
        m_scale = scale;
    }

    // probably most important method as it calculates the final transformation 
    DirectX::XMMATRIX Mesh::GetTransformXM() const noexcept
    {
        return DirectX::XMMatrixScaling(m_scale.x, m_scale.y, m_scale.z) *
               DirectX::XMMatrixRotationRollPitchYaw(m_rotation.x, m_rotation.y, m_rotation.z) *
               DirectX::XMMatrixTranslation(m_position.x, m_position.y, m_position.z);
    }
}
