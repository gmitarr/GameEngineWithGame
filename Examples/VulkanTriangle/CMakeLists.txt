if (CMAKE_VERSION VERSION_LESS 3.21)
    message(FATAL_ERROR "The Vulkan triangle example requires CMake 3.21 or newer")
endif()

find_package(Vulkan REQUIRED)
if (Vulkan_GLSLC_EXECUTABLE)
    set(VULKAN_SHADER_COMPILER "${Vulkan_GLSLC_EXECUTABLE}")
    set(VULKAN_SHADER_ARGS)
elseif (Vulkan_GLSLANG_VALIDATOR_EXECUTABLE)
    set(VULKAN_SHADER_COMPILER "${Vulkan_GLSLANG_VALIDATOR_EXECUTABLE}")
    set(VULKAN_SHADER_ARGS -V)
else()
    message(FATAL_ERROR "Vulkan example requires glslc or glslangValidator from the Vulkan SDK")
endif()

add_executable(VulkanTriangle WIN32 main.cpp)
target_compile_features(VulkanTriangle PRIVATE cxx_std_17)
target_link_libraries(VulkanTriangle PRIVATE Vulkan::Vulkan)

foreach(SHADER triangle.vert triangle.frag)
    add_custom_command(
        OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/${SHADER}.spv"
        COMMAND "${VULKAN_SHADER_COMPILER}" ${VULKAN_SHADER_ARGS} "${CMAKE_CURRENT_SOURCE_DIR}/${SHADER}"
                -o "${CMAKE_CURRENT_BINARY_DIR}/${SHADER}.spv"
        DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/${SHADER}"
        VERBATIM
    )
    list(APPEND VULKAN_SHADERS "${CMAKE_CURRENT_BINARY_DIR}/${SHADER}.spv")
endforeach()

add_custom_target(VulkanTriangleShaders DEPENDS ${VULKAN_SHADERS})
add_dependencies(VulkanTriangle VulkanTriangleShaders)
add_custom_command(TARGET VulkanTriangle POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different ${VULKAN_SHADERS} "$<TARGET_FILE_DIR:VulkanTriangle>"
    VERBATIM
)