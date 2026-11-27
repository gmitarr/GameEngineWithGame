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
        std::vector<unsigned int> indices;
        std::unordered_map<std::string, unsigned int> vertexLookup;

        std::string line;
        while (std::getline(input, line))
        {
            std::istringstream stream(line);
            std::string type;
            stream >> type;

            if (type == "v")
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
                        if (existing != vertexLookup.end())
                        {
                            indices.push_back(existing->second);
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
                            vertex.texcoord[1] = texcoords[texcoordIndex][1];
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
                        indices.push_back(vertexIndex);
                    }
                }
            }
        }

        if (vertices.empty() || indices.empty())
            throw std::runtime_error("OBJ mesh contains no renderable triangles: " + meshPath.string());

        AddBind(std::make_unique<VertexBuffer>(graphics, vertices));
        AddIndexBuffer(std::make_unique<IndexBuffer>(graphics, indices));

        auto pvs = std::make_unique<VertexShader>(graphics, L"/Shaders/MeshVertexShader.cso");
        auto pvsbc = pvs->GetBytecode();
        AddBind(std::move(pvs));
        if (texturePath.empty())
            AddBind(std::make_unique<PixelShader>(graphics, L"/Shaders/MeshUntexturedPixelShader.cso"));
        else
            AddBind(std::make_unique<PixelShader>(graphics, L"/Shaders/MeshPixelShader.cso"));

        const std::vector<D3D11_INPUT_ELEMENT_DESC> layout =
        {
            {"Position", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0},
            {"Texcoord", 0, DXGI_FORMAT_R32G32_FLOAT, 0, 12, D3D11_INPUT_PER_VERTEX_DATA, 0},
            {"Normal", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 20, D3D11_INPUT_PER_VERTEX_DATA, 0}
        };

        AddBind(std::make_unique<InputLayout>(graphics, layout, pvsbc.Get()));
        AddBind(std::make_unique<Topology>(graphics, D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST));
        AddBind(std::make_unique<RasterizerState>(graphics, cullMode));
        AddBind(std::make_unique<PixelConstantBuffer<MeshLightData>>(graphics, light, 1u));
        if (!texturePath.empty())
            AddBind(std::make_unique<Texture>(graphics, texturePath));
        AddBind(std::make_unique<TransformCbuf>(graphics, *this));
    }

    void Mesh::SetTransform(const DirectX::XMFLOAT3& position,
                            const DirectX::XMFLOAT3& rotation,
                            const DirectX::XMFLOAT3& scale) noexcept
    {
        m_position = position;
        m_rotation = rotation;
        m_scale = scale;
    }

    DirectX::XMMATRIX Mesh::GetTransformXM() const noexcept
    {
        return DirectX::XMMatrixScaling(m_scale.x, m_scale.y, m_scale.z) *
               DirectX::XMMatrixRotationRollPitchYaw(m_rotation.x, m_rotation.y, m_rotation.z) *
               DirectX::XMMatrixTranslation(m_position.x, m_position.y, m_position.z);
    }
}
