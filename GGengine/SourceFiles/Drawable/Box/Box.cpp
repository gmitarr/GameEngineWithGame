




// your code here
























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
