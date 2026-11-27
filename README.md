# GameEngineWithGame

NOTICE: Use Launch command for build. 
        Do not use CMake Extension, where .dll and .exe are built in different folders.


TO DO:
1. clang einbauen
2. Subrepositorys einbauen?
3. 


From boxes to textured meshes, the main additions were:

32-bit index support
Complex meshes can have more than 65,535 vertices, so IndexBuffer gained DXGI_FORMAT_R32_UINT support alongside R16_UINT.

A mesh vertex format
Added a vertex containing:

3D position
2D texture coordinate
3D normal
Boxes usually use only positions or position-plus-face-color data.

OBJ loading
Added a Mesh drawable that reads:

v positions
vt texture coordinates
vn normals
f triangles
It triangulates faces and expands indices into a GPU-friendly vertex buffer.

Mesh shaders
Added HLSL shaders matching the new vertex layout:

Vertex shader transforms position and forwards UV/normals.
Pixel shader supports lighting and texture sampling.
Camera/view support
Updated the pipeline so the vertex transform became:

Model × View × Projection

Boxes and meshes now use a camera instead of only a fixed projection.

Generated and loaded geometry
Boxes remain hand-coded IDrawable objects. OBJ meshes use loaded vertex/index data and can represent houses, terrain, spheres, and other complex geometry.

Texture resources
Added:

Texture to decode JPEG/PNG and create an ID3D11ShaderResourceView
Sampler to control UV filtering and wrapping
Texture pixel shaders and an untextured fallback path
Texture binding in t0 and sampler binding in s0
Sky and ground objects
The sky is now a separate inside-visible mesh, typically a large sphere. The plane is a separate ground mesh, like the houses and boxes.

C++ and build changes
Enabled C++17 for std::filesystem and added mesh/shader/texture source files to CMake.

The minimum production pipeline for a textured mesh is: OBJ or another model parser → vertex buffer → index buffer → input layout → transform buffer → texture resource → sampler → vertex/pixel shaders → DrawIndexed.
