# GameEngineWithGame

NOTICE: Use Launch command for build. 
        Do not use CMake Extension, where .dll and .exe are built in different folders.


TO DO:
1. clang einbauen
2. Subrepositorys einbauen?
3. 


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
const GGengine::MeshLightData sunLight{
        {0.35f, 0.85f, -0.4f, 0.2f},  // direction toward the light; ambient strength
        {1.0f, 0.94f, 0.78f, 1.0f}    // light color; intensity
};

auto house = std::make_unique<GGengine::Mesh>(
        graphics,
        L"Assets/Meshes/house.obj",
        L"Assets/Textures/house_wood.jpg",
        sunLight
);
```

The shader compares the surface normal with the light direction to calculate diffuse brightness, then adds the ambient contribution. This is a directional-light approximation of sunlight: it has a direction, not a position, and does not cast shadows. Light data is bound per mesh. In the sample scene, the house receives `sunLight`, while the sky mesh uses zero direct-light intensity and full ambient strength so its sky texture remains unchanged. The plane uses its own shader and is not affected by this mesh light buffer.

Mesh normals are currently used in object space. The house is not rotated; rotating meshes will need their normals transformed into world space for lighting to remain correct.
