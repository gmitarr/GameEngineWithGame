#include "Window.h"
#include "Graphics.h"
#include <math.h>
#include <iostream> // Include iostream for printing
#include "ConstantBuffer.h"
#include "VertexBuffer.h"
#include "InputLayout.h"
#include "IndexBuffer.h"
#include "VertexShader.h"
#include "PixelShader.h"
// #include ""

        struct Vertex
        {
            struct
            {
                float x, y, z; // Position
            } pos;
        };

        /***********************************************************/
        // const Vertex vertices[] =
        // {
        //     // Front face
        //     {normX + 0.5f, 0.5f + normY, 0.5f, 1.0f, 0.0f, 0.0f},  // Top Right (Red)
        //     {normX + 0.5f, -0.5f + normY, 0.5f, 0.0f, 1.0f, 0.0f}, // Bottom Right (Green)
        //     {normX + -0.5f, -0.5f + normY, 0.5f, 0.0f, 0.0f, 1.0f}, // Bottom Left (Blue)
        //     {normX + -0.5f, 0.5f + normY, 0.5f, 1.0f, 1.0f, 0.0f}, // Top Left (Yellow)

        //     // Back face
        //     {normX + 0.5f, 0.5f + normY, -0.5f, 1.0f, 0.0f, 1.0f}, // Top Right (Magenta)
        //     {normX + 0.5f, -0.5f + normY, -0.5f, 0.0f, 1.0f, 1.0f}, // Bottom Right (Cyan)
        //     {normX + -0.5f, -0.5f + normY, -0.5f, 1.0f, 1.0f, 1.0f}, // Bottom Left (White)
        //     {normX + -0.5f, 0.5f + normY, -0.5f, 0.0f, 1.0f, 0.0f}, // Top Left (Black)
        // };

        const Vertex vertices[] =
            {
                // Back face
                {0.5f, -0.5f, -0.5f}, // Bottom right (Magenta)
                {0.5f, -0.5f, 0.5f},  // Top Right (Cyan)
                {0.5f, 0.5f, -0.5f},  // Top Left (White)
                {0.5f, 0.5f, 0.5f},   // Top Right (Black)

                // Front face
                {-0.5f, -0.5f, -0.5f}, // Bottom Left (Red)
                {-0.5f, -0.5f, 0.5f},  // Bottom Right (Green)
                {-0.5f, 0.5f, -0.5f},  // Top Left (Blue)
                {-0.5f, 0.5f, 0.5f},   // Top Right (Yellow)

            };

        /***********************************************************/

        // VERTEX BUFFER
        // Empty Vertex Buffer COM object
        Microsoft::WRL::ComPtr<ID3D11Buffer> pVertexBuffer;
        // Buffer Descriptor
        D3D11_BUFFER_DESC bd = {};
        bd.BindFlags = D3D11_BIND_VERTEX_BUFFER;
        bd.Usage = D3D11_USAGE_DEFAULT;
        bd.CPUAccessFlags = 0u;
        bd.MiscFlags = 0u;
        bd.ByteWidth = sizeof(vertices);
        bd.StructureByteStride = sizeof(Vertex);
        // Subresource Data
        D3D11_SUBRESOURCE_DATA sd = {};
        sd.pSysMem = vertices;

        /***********************************************************/

        /* Creating the Vertex Buffer with this function by passing:
         * the vertex buffer COM object
         * the buffer descriptor
         * and the subresource data
         */
        m_pDevice->CreateBuffer(&bd, &sd, &pVertexBuffer);

        // we are setting the vertex buffer to the input assembler stage of the pipeline
        // the GPU can access it during the draw call
        const UINT stride = sizeof(Vertex);
        const UINT offset = 0u;
        m_pContext->IASetVertexBuffers(0u, 1u, pVertexBuffer.GetAddressOf(), &stride, &offset);


        // INDEX BUFFER
        // Indices for the cube vertices in the vertex buffer
        const unsigned short indices[] =
            {
                0,
                2,
                1, // -x
                1,
                2,
                3,

                4,
                5,
                6, // +x
                5,
                7,
                6,

                0,
                1,
                5, // -y
                0,
                5,
                4,

                2,
                6,
                7, // +y
                2,
                7,
                3,

                0,
                4,
                6, // -z
                0,
                6,
                2,

                1,
                3,
                7, // +z
                1,
                7,
                5,
            };

// PREDECLERATIONS
VOID TriangleExample(GGengine::Graphics *graphics, int *i);
VOID HexagonWithoutIndicesExample(GGengine::Graphics *graphics, int *i);
VOID HexagonWithIndicesExample(GGengine::Graphics *graphics, int *i, LPPOINT MousePosition);
VOID CubeExample(GGengine::Graphics *graphics, int *i, LPPOINT MousePosition, Window *window);
// PREDECLERATIONS

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, INT nCmdShow)
{

    struct Vertex
    {
        struct
        {
            float x, y, z; // Position
        } pos;
    };

    /***********************************************************/
    // const Vertex vertices[] =
    // {
    //     // Front face
    //     {normX + 0.5f, 0.5f + normY, 0.5f, 1.0f, 0.0f, 0.0f},  // Top Right (Red)
    //     {normX + 0.5f, -0.5f + normY, 0.5f, 0.0f, 1.0f, 0.0f}, // Bottom Right (Green)
    //     {normX + -0.5f, -0.5f + normY, 0.5f, 0.0f, 0.0f, 1.0f}, // Bottom Left (Blue)
    //     {normX + -0.5f, 0.5f + normY, 0.5f, 1.0f, 1.0f, 0.0f}, // Top Left (Yellow)

    //     // Back face
    //     {normX + 0.5f, 0.5f + normY, -0.5f, 1.0f, 0.0f, 1.0f}, // Top Right (Magenta)
    //     {normX + 0.5f, -0.5f + normY, -0.5f, 0.0f, 1.0f, 1.0f}, // Bottom Right (Cyan)
    //     {normX + -0.5f, -0.5f + normY, -0.5f, 1.0f, 1.0f, 1.0f}, // Bottom Left (White)
    //     {normX + -0.5f, 0.5f + normY, -0.5f, 0.0f, 1.0f, 0.0f}, // Top Left (Black)
    // };

    const Vertex vertices[] =
        {
            // Back face
            {0.5f, -0.5f, -0.5f}, // Bottom right (Magenta)
            {0.5f, -0.5f, 0.5f},  // Top Right (Cyan)
            {0.5f, 0.5f, -0.5f},  // Top Left (White)
            {0.5f, 0.5f, 0.5f},   // Top Right (Black)

            // Front face
            {-0.5f, -0.5f, -0.5f}, // Bottom Left (Red)
            {-0.5f, -0.5f, 0.5f},  // Bottom Right (Green)
            {-0.5f, 0.5f, -0.5f},  // Top Left (Blue)
            {-0.5f, 0.5f, 0.5f},   // Top Right (Yellow)

        };

    /***********************************************************/

    // VERTEX BUFFER
    // Empty Vertex Buffer COM object
    Microsoft::WRL::ComPtr<ID3D11Buffer> pVertexBuffer;
    // Buffer Descriptor
    D3D11_BUFFER_DESC bd = {};
    bd.BindFlags = D3D11_BIND_VERTEX_BUFFER;
    bd.Usage = D3D11_USAGE_DEFAULT;
    bd.CPUAccessFlags = 0u;
    bd.MiscFlags = 0u;
    bd.ByteWidth = sizeof(vertices);
    bd.StructureByteStride = sizeof(Vertex);
    // Subresource Data
    D3D11_SUBRESOURCE_DATA sd = {};
    sd.pSysMem = vertices;

    /***********************************************************/

    /* Creating the Vertex Buffer with this function by passing:
     * the vertex buffer COM object
     * the buffer descriptor
     * and the subresource data
     */
    m_pDevice->CreateBuffer(&bd, &sd, &pVertexBuffer);

    // we are setting the vertex buffer to the input assembler stage of the pipeline
    // the GPU can access it during the draw call
    const UINT stride = sizeof(Vertex);
    const UINT offset = 0u;
    m_pContext->IASetVertexBuffers(0u, 1u, pVertexBuffer.GetAddressOf(), &stride, &offset);


    // INDEX BUFFER
    // Indices for the cube vertices in the vertex buffer
    const unsigned short indices[] =
        {
            0,
            2,
            1, // -x
            1,
            2,
            3,

            4,
            5,
            6, // +x
            5,
            7,
            6,

            0,
            1,
            5, // -y
            0,
            5,
            4,

            2,
            6,
            7, // +y
            2,
            7,
            3,

            0,
            4,
            6, // -z
            0,
            6,
            2,

            1,
            3,
            7, // +z
            1,
            7,
            5,
        };

    Window window(L"First VSCode Window", hInstance);
    window.RegisterNewClass();
    window.CallWindow(nCmdShow);

    GGengine::Graphics graphics(window.GetHWND(), &window);
    GGengine::VertexBuffer vb(graphics, indices);


    // testing start
            struct ConstantBuffer
        {
            DirectX::XMMATRIX transform;
        };
            const ConstantBuffer cb =
            {
                {DirectX::XMMatrixTranspose(
                    // DirectX::XMMatrixScaling(1.0f, 1.0f, 1.0f) *
                    // DirectX::XMMatrixPerspectiveFovLH(DirectX::XM_PIDIV4, width / height, 0.1f, 10.0f)
                    DirectX::XMMatrixPerspectiveLH(1.0f, 3.0f / 4.0f, 0.5f, 10.0f))}};

    GGengine::VertexConstantBuffer<ConstantBuffer> vertexConstantBuffer(graphics, cb);
    vertexConstantBuffer.Bind(graphics);
    vertexConstantBuffer.Update(graphics,cb );
    // testing end

    // Run the message loop.

    MSG msg = {0};
    int *i = new int; // Allocate memory for the integer and initialize it to 0
    *i = 0;           // Set the value of the integer to 0
    // while (GetMessage(&msg, NULL, 0, 0) > 0) // old code

    while (msg.message != WM_QUIT) // while the message is not WM_QUIT
    {

        // If there are Window messages then process them.
        if (PeekMessage(&msg, 0, 0, 0, PM_REMOVE)) // run this and check if there is a message
        {
            // translate and send message
            TranslateMessage(&msg);
            DispatchMessage(&msg); // This calls WindowProc
        }
        else
        {

            // TriangleExample(&graphics, i);
            //  HexagonWithoutIndicesExample(&graphics, i);
            //  HexagonWithIndicesExample(&graphics, i, window.GetMousePosition());
            CubeExample(&graphics, i, window.GetMousePosition(), &window);
        }
    }

    delete i; // Deallocate the memory for the integer

    return 0;
}

// EXAMPLE CODE
void TriangleExample(GGengine::Graphics *graphics, int *i)
{

    if (*i <= 10000)
    {
        float speed = 0.1f;
        float amplitude = 0.1f;

        // Calculate a slow offset using a sine wave
        float slowOffset = sin(*i * speed) * amplitude;  // Adjust speed and amplitude
        float slowOffset2 = cos(*i * speed) * amplitude; // Adjust speed and amplitude
        float slowOffset3 = cos(*i * speed) * amplitude; // Adjust speed and amplitude
        graphics->ClearBuffer(0.0f, 0.0f, 0.0f);         // Clear to black
        graphics->DrawTestTriangle(slowOffset, slowOffset2, slowOffset3);
        graphics->EndFrame();
        (*i)++;
    }
    else
    {
        *i = 0;
    }
}

VOID HexagonWithoutIndicesExample(GGengine::Graphics *graphics, int *i)
{
    if (*i <= 10000)
    {
        float speed = 0.1f;
        float amplitude = 0.1f;

        // Calculate a slow offset using a sine wave
        float slowOffset = sin(*i * speed) * amplitude; // Adjust speed and amplitude
        graphics->ClearBuffer(0.0f, 0.0f, 0.0f);        // Clear to black
        graphics->DrawTestHexagonWithoutIndices(slowOffset);
        graphics->EndFrame();
        (*i)++;
    }
    else
    {
        *i = 0;
    }
}

VOID HexagonWithIndicesExample(GGengine::Graphics *graphics, int *i, LPPOINT MousePosition)
{
    if (*i <= 10000)
    {
        float speed = 0.05f;
        float offset = 0.25f;
        float amplitude = 0.25f;
        float angle = sin(*i * speed) * amplitude + offset; // Calculate the rotation angle
        graphics->ClearBuffer(0.0f, 0.0f, 0.0f);            // Clear to black
        graphics->DrawTestHexagonWithIndices(angle, MousePosition);
        graphics->EndFrame();
        (*i)++;
    }
    else
    {
        *i = 0;
    }
}

VOID CubeExample(GGengine::Graphics *graphics, int *i, LPPOINT MousePosition, Window *window)
{
    float speed = 0.01f;
    float amplitude = 1.0f;

    LPPOINT SecondCubePosition = new POINT;
    // Es müssen die Maus Koordinaten übergeben werden (die Daten unten sind die Mitte des Rects)
    // Die koordinaten werden normiert
    SecondCubePosition->x = 725; // Use LONG values
    SecondCubePosition->y = 400; // Use LONG values
    // Calculate a slow offset using a sine wave
    float slowOffset = *i * speed * amplitude; // Adjust speed and amplitude
    graphics->ClearBuffer(0.0f, 0.0f, 0.0f);   // Clear to black
    graphics->DrawTestCube(slowOffset, MousePosition, window->GetZoomLevel());
    graphics->DrawTestCube(slowOffset, SecondCubePosition, 5.0f);
    graphics->EndFrame();
    (*i)++;
    delete SecondCubePosition;
}

