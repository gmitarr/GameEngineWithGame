# GameEngineWithGame

NOTICE: Use Launch command for build. 
        Do not use CMake Extension, where .dll and .exe are built in different folders.

## Clone

The tutorial assets are tracked as a Git submodule. Clone with:

```powershell
git clone --recurse-submodules git@github.com:gmitarr/GameEngineWithGame.git
```

For an existing checkout, initialize it with `git submodule update --init --recursive`.

The `External/PardCodeTutorial` submodule tracks the upstream `AssetsAndLibs` branch. It provides the tutorial's meshes, materials, textures, and libraries. CMake's post-build step stages the submodule assets beside the game executable because the runtime loads assets from paths relative to the executable. It then overlays this project's `Assets` folder, so project-specific files take precedence, and stages the compiled shaders beside the executable.

The upstream high-resolution sphere OBJ references `sphere2.mtl`, while the submodule provides `sphere.mtl`. The post-build step copies that file under the expected name so the OBJ material reference resolves.


TO DO:
1. clang einbauen

## Vulkan Triangle Example

The optional standalone triangle uses Vulkan directly and does not change the DirectX game renderer. Install the [Vulkan SDK](https://vulkan.lunarg.com/sdk/home), including either `glslc` or `glslangValidator`, and use CMake 3.21 or newer. Open a new terminal after installing the SDK so `VULKAN_SDK` is available.

```powershell
cmake -S . -B build-vulkan -A x64 -DBUILD_VULKAN_EXAMPLE=ON
cmake --build build-vulkan --config Debug --target VulkanTriangle
.\build-vulkan\Examples\VulkanTriangle\Debug\VulkanTriangle.exe
```

The example creates a separate Win32 window, Vulkan device and swapchain, and draws a triangle using GLSL shaders compiled to SPIR-V. The regular game build does not require the Vulkan SDK.


# DOCUMENTATION
## From Boxes to Textured Meshes

The renderer has grown from hand-built boxes to loading and displaying textured 3D assets:

- **Mesh data:** Vertices contain positions, UV texture coordinates, and normals. The index buffer supports both 16-bit and 32-bit indices.
- **OBJ loading:** The `Mesh` drawable reads positions (`v`), UVs (`vt`), normals (`vn`), and faces (`f`), then triangulates faces for indexed drawing.
- **Shaders:** Mesh vertex and pixel shaders handle transforms, texture sampling, and lighting.
- **Camera:** Objects are rendered with model, view, and projection transforms, allowing the camera to move around the scene.
- **Textures:** WIC loads image files into Direct3D shader resources; a sampler controls filtering and UV wrapping.
- **Scene objects:** The house and sky are loaded meshes. The ground plane is generated geometry with its own texture.
- **Build:** C++17 is enabled for `std::filesystem`, and CMake compiles the HLSL shaders as part of the build.

The textured-mesh path is: OBJ file -> vertex and index buffers -> input layout and shaders -> transform and light constant buffers -> texture and sampler -> indexed draw.

## Lighting

Textured meshes use a directional light supplied through a pixel-shader constant buffer at register `b1`. The light is configured in C++ with `MeshLightData`, rather than having its direction or color hardcoded in HLSL:

```cpp
auto house = std::make_unique<GGengine::Mesh>(
        graphics,
        L"Assets/Meshes/house.obj",
        L"Assets/Textures/house_wood.jpg",
        m_lighting.Sunlight()
);

auto sky = std::make_unique<GGengine::Mesh>(
        graphics,
        L"Assets/Meshes/sphere_hq.obj",
        L"Assets/Textures/sky.jpg",
        D3D11_CULL_NONE,
        m_lighting.UnlitSky()
);
```

The [`SceneLighting`](App/game/SceneLighting.h) class stores the scene's light presets. The shader compares the surface normal with the light direction to calculate diffuse brightness, then adds the ambient contribution. This is a directional-light approximation of sunlight: it has a direction, not a position, and does not cast shadows. Light data is bound per mesh. In the sample scene, the house receives the sunlight preset, while the sky mesh uses zero direct-light intensity and full ambient strength so its sky texture remains unchanged. The plane uses its own shader and is not affected by this mesh light buffer.

Mesh normals are currently used in object space. The house is not rotated; rotating meshes will need their normals transformed into world space for lighting to remain correct.

## Anti-Aliasing

The renderer uses 4x multisample anti-aliasing (MSAA) when the graphics device supports it for both the color and depth formats. It keeps the swap-chain back buffer single-sampled and renders the scene into separate 4-sample color and depth buffers. Multiple coverage samples along triangle edges are used to smooth jagged boundaries.

At the end of each frame, `Graphics::EndFrame()` resolves the multisampled color buffer into the back buffer with `ResolveSubresource`, then presents that back buffer. If the device does not support 4x MSAA for both formats, the renderer falls back to single-sample buffers. The `Present(1, 0)` call separately enables vertical-sync waiting; it is not the MSAA resolve step.

Press `Esc` to open the game menu. Choose **Settings** to turn 4x MSAA on or off; the checkbox is disabled when the graphics device does not support it. In Settings, press `Esc` to return to the menu. From the menu, press `Esc` or choose **Resume** to return to the game. Use **Quit** to close the game.
