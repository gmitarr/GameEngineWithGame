



#include "Box.h"
#include "VertexBuffer.h"
#include "VertexShader.h"
#include "PixelShader.h"
#include "ConstantBuffer.h"
#include "InputLayout.h"
#include "Topology.h"
#include "TransformCbuf.h"

namespace GGengine {
    
Box::Box(Graphics &graphics, std::mt19937 &rng,
    std::uniform_real_distribution<float> &adist,
    std::uniform_real_distribution<float> &ddist,
    std::uniform_real_distribution<float> &odist,
    std::uniform_real_distribution<float> &rdist)
    :
    r(rdist (rng)),
    droll(ddist(rng)),
    dpitch(ddist(rng)),
    dyaw(ddist(rng)),
    dphi(odist(rng)),
    dtheta(odist(rng)),
    dchi(odist(rng)),
    chi(adist(rng)),
    theta(adist(rng)),
    phi(adist(rng))
    {
        struct Vertex
        {
            struct 
            {
                float x;
                float y;
                float z;
            }pos;
        };
        const std::vector<Vertex> vertices = 
        {
        // Back face
        {1.0f, -1.0f, -1.0f}, // Bottom right (Magenta)
        {1.0f, -1.0f, 1.0f},  // Top Right (Cyan)
        {1.0f, 1.0f, -1.0f},  // Top Left (White)
        {1.0f, 1.0f, 1.0f},   // Top Right (Black)

        // Front face
        {-1.0f, -1.0f, -1.0f}, // Bottom Left (Red)
        {-1.0f, -1.0f, 1.0f},  // Bottom Right (Green)
        {-1.0f, 1.0f, -1.0f},  // Top Left (Blue)
        {-1.0f, 1.0f, 1.0f},   // Top Right (Yellow)
        };


    //     struct
	// 	{
	// 		float x;
	// 		float y;
	// 		float z;
	// 	} pos;
	// };
	// const std::vector<Vertex> vertices =
	// {
	// 	{ -1.0f,-1.0f,-1.0f },
	// 	{ 1.0f,-1.0f,-1.0f },
	// 	{ -1.0f,1.0f,-1.0f },
	// 	{ 1.0f,1.0f,-1.0f },
	// 	{ -1.0f,-1.0f,1.0f },
	// 	{ 1.0f,-1.0f,1.0f },
	// 	{ -1.0f,1.0f,1.0f },
	// 	{ 1.0f,1.0f,1.0f },
	// };
        AddBind( std::make_unique<VertexBuffer>(graphics, vertices));

        auto pvs = std::make_unique<VertexShader>(graphics, L"/Shaders/VertexShader.cso");
 
        auto pvsbc = pvs->GetBytecode();
        AddBind(std::move(pvs));

        AddBind(std::make_unique<PixelShader>(graphics, L"/Shaders/PixelShader.cso"));
        

        const std::vector<unsigned short> indices = 
        {
                0,2,1, // -x
                1,2,3,

                4,5,6, // +x
                5,7,6,

                0,1,5, // -y
                0,5,4,

                2,6,7, // +y
                2,7,3,

                0,4,6, // -z
                0,6,2,

                1,3,7, // +z
                1,7,5,
        };

        // const std::vector<unsigned short> indices =
        // {
        //     0,2,1, 2,3,1,
        //     1,3,5, 3,7,5,
        //     2,6,3, 3,6,7,
        //     4,5,7, 4,7,6,
        //     0,4,2, 2,4,6,
        //     0,1,4, 1,5,4
        // };
        AddIndexBuffer(std::make_unique<IndexBuffer>(graphics, indices));

                // CONSTANT BUFFER: PIXEL
                struct ConstantBuffer2
                {
                    struct
                    {
                        float r;
                        float g;
                        float b;
                        float a;
                    } face_colors[6];
                };

        const ConstantBuffer2 cb2 =
        {
            {
                {1.0f, 0.0f, 0.0f}, // Front face (Red)
                {0.0f, 1.0f, 0.0f}, // Back face (Green)
                {0.0f, 0.0f, 1.0f}, // Top face (Blue)
                {1.0f, 1.0f, 0.0f}, // Bottom face (Yellow)
                {1.0f, 0.0f, 1.0f}, // Left face (Magenta)
                {0.0f, 1.0f, 1.0f}  // Right face (Cyan)
            }};

        // struct ConstantBuffer2
        // {
        //     struct
        //     {
        //         float r;
        //         float g;
        //         float b;
        //         float a;
        //     } face_colors[6];
        // };
        // const ConstantBuffer2 cb2 =
        // {
        //     {
        //         { 1.0f,0.0f,1.0f },
        //         { 1.0f,0.0f,0.0f },
        //         { 0.0f,1.0f,0.0f },
        //         { 0.0f,0.0f,1.0f },
        //         { 1.0f,1.0f,0.0f },
        //         { 0.0f,1.0f,1.0f },
        //     }
        // };

            AddBind(std::make_unique<PixelConstantBuffer<ConstantBuffer2>>(graphics, cb2));
            
            const std::vector<D3D11_INPUT_ELEMENT_DESC> ied =
            {
                    // THE NAMES HAVE TO BE USED IN THE SHADER AS VARIABLES
                    {"Position", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0}
            };
            AddBind(std::make_unique<InputLayout>(graphics, ied, pvsbc.Get()));

            
            AddBind(std::make_unique<Topology>(graphics,D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST));

            AddBind(std::make_unique<TransformCbuf>(graphics, *this));
        
    } // end constructor

    VOID Box::Update(float dt) noexcept
    {
        roll += droll * dt;
        pitch += dpitch * dt;
        yaw += dyaw * dt;
        theta += dtheta * dt;
        phi += dphi * dt;
        chi += dchi * dt;
    }

    DirectX::XMMATRIX Box::GetTransformXM() const noexcept 
    {
        return 
        DirectX::XMMatrixRotationRollPitchYaw( pitch,yaw,roll ) *
        DirectX::XMMatrixTranslation( r,0.0f,0.0f ) *
        DirectX::XMMatrixRotationRollPitchYaw( theta,phi,chi )*
        DirectX::XMMatrixTranslation(0.0f, 0.0f, 20.0f);
    }

}













// #include "Box.h"
// #include "IndexBuffer.h"
// #include "VertexBuffer.h"

// namespace GGengine
// {

// struct Vertex
// {
//     DirectX::XMFLOAT3 pos;
// };

// Box::Box(Graphics &graphics)
// {
//     // Define vertices for a cube
//     std::vector<Vertex> vertices = {
//         { {-1.0f, -1.0f, -1.0f} },
//         { { 1.0f, -1.0f, -1.0f} },
//         { {-1.0f,  1.0f, -1.0f} },
//         { { 1.0f,  1.0f, -1.0f} },
//         { {-1.0f, -1.0f,  1.0f} },
//         { { 1.0f, -1.0f,  1.0f} },
//         { {-1.0f,  1.0f,  1.0f} },
//         { { 1.0f,  1.0f,  1.0f} },
//     };

//     // Define indices for a cube
//     std::vector<unsigned short> indices = {
//         0, 2, 1, 2, 3, 1,
//         1, 3, 5, 3, 7, 5,
//         2, 6, 3, 3, 6, 7,
//         4, 5, 7, 4, 7, 6,
//         0, 4, 2, 2, 4, 6,
//         0, 1, 4, 1, 5, 4
//     };

//     // Create and add vertex buffer
//     AddBind(std::make_unique<VertexBuffer>(graphics, vertices));

//     // Create and add index buffer
//     AddIndexBuffer(std::make_unique<IndexBuffer>(graphics, indices));

//     // Initialize transform matrix
//     DirectX::XMStoreFloat4x4(&m_transform, DirectX::XMMatrixIdentity());
// }

// DirectX::XMMATRIX Box::GetTransformXM() const noexcept
// {
//     return DirectX::XMLoadFloat4x4(&m_transform);
// }

// } // namespace GGengine
