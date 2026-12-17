#define VK_USE_PLATFORM_WIN32_KHR
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <vulkan/vulkan.h>

#include <algorithm>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <limits>
#include <stdexcept>
#include <string>
#include <vector>

namespace
{
    void Check(VkResult result, const char* message)
    {
        if (result != VK_SUCCESS)
            throw std::runtime_error(std::string(message) + " (VkResult " + std::to_string(result) + ")");
    }

    std::vector<std::uint32_t> ReadShader(const wchar_t* name)
    {
        wchar_t executable[MAX_PATH] = {};
        if (!GetModuleFileNameW(nullptr, executable, MAX_PATH))
            throw std::runtime_error("Failed to find the executable directory");
        const auto path = std::filesystem::path(executable).parent_path() / name;
        std::ifstream input(path, std::ios::binary | std::ios::ate);
        if (!input)
            throw std::runtime_error("Failed to open compiled shader: " + path.string());
        const auto size = input.tellg();
        if (size <= 0 || static_cast<std::size_t>(size) % sizeof(std::uint32_t) != 0)
            throw std::runtime_error("Invalid compiled shader: " + path.string());
        std::vector<std::uint32_t> code(static_cast<std::size_t>(size) / sizeof(std::uint32_t));
        input.seekg(0);
        if (!input.read(reinterpret_cast<char*>(code.data()), static_cast<std::streamsize>(size)))
            throw std::runtime_error("Failed to read compiled shader: " + path.string());
        return code;
    }

    class Triangle
    {
    public:
        ~Triangle()
        {
            if (m_device)
            {
                vkDeviceWaitIdle(m_device);
                CleanupSwapchain();
                if (m_imageAvailable) vkDestroySemaphore(m_device, m_imageAvailable, nullptr);
                if (m_fence) vkDestroyFence(m_device, m_fence, nullptr);
                if (m_commandPool) vkDestroyCommandPool(m_device, m_commandPool, nullptr);
                vkDestroyDevice(m_device, nullptr);
            }
            if (m_surface) vkDestroySurfaceKHR(m_instance, m_surface, nullptr);
            if (m_instance) vkDestroyInstance(m_instance, nullptr);
            if (m_window && IsWindow(m_window)) DestroyWindow(m_window);
        }

        void Run(HINSTANCE instance, int showCommand)
        {
            WNDCLASSW windowClass = {};
            windowClass.lpfnWndProc = WindowProc;
            windowClass.hInstance = instance;
            windowClass.hCursor = LoadCursorW(nullptr, IDC_ARROW);
            windowClass.lpszClassName = L"VulkanTriangleExample";
            if (!RegisterClassW(&windowClass))
                throw std::runtime_error("Failed to register window class");
            m_window = CreateWindowExW(0, windowClass.lpszClassName, L"Vulkan Triangle",
                WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT, 800, 600,
                nullptr, nullptr, instance, nullptr);
            if (!m_window)
                throw std::runtime_error("Failed to create window");

            CreateInstance();
            VkWin32SurfaceCreateInfoKHR surfaceInfo{VK_STRUCTURE_TYPE_WIN32_SURFACE_CREATE_INFO_KHR};
            surfaceInfo.hinstance = instance;
            surfaceInfo.hwnd = m_window;
            Check(vkCreateWin32SurfaceKHR(m_instance, &surfaceInfo, nullptr, &m_surface), "Failed to create surface");
            CreateDevice();
            CreateCommands();
            CreateSwapchain();
            ShowWindow(m_window, showCommand);

            MSG message = {};
            while (message.message != WM_QUIT)
            {
                while (PeekMessageW(&message, nullptr, 0, 0, PM_REMOVE))
                {
                    TranslateMessage(&message);
                    DispatchMessageW(&message);
                }
                if (message.message == WM_QUIT) break;
                if (IsIconic(m_window))
                {
                    WaitMessage();
                    continue;
                }
                DrawFrame();
            }
        }

    private:
        static LRESULT CALLBACK WindowProc(HWND window, UINT message, WPARAM wParam, LPARAM lParam)
        {
            if (message == WM_DESTROY)
            {
                PostQuitMessage(0);
                return 0;
            }
            return DefWindowProcW(window, message, wParam, lParam);
        }

        void CreateInstance()
        {
            const char* extensions[] = {VK_KHR_SURFACE_EXTENSION_NAME, VK_KHR_WIN32_SURFACE_EXTENSION_NAME};
            VkApplicationInfo app{VK_STRUCTURE_TYPE_APPLICATION_INFO};
            app.pApplicationName = "Vulkan Triangle";
            app.apiVersion = VK_API_VERSION_1_0;
            VkInstanceCreateInfo info{VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO};
            info.pApplicationInfo = &app;
            info.enabledExtensionCount = 2;
            info.ppEnabledExtensionNames = extensions;
            Check(vkCreateInstance(&info, nullptr, &m_instance), "Failed to create Vulkan instance");
        }

        void CreateDevice()
        {
            std::uint32_t count = 0;
            Check(vkEnumeratePhysicalDevices(m_instance, &count, nullptr), "Failed to enumerate GPUs");
            std::vector<VkPhysicalDevice> devices(count);
            Check(vkEnumeratePhysicalDevices(m_instance, &count, devices.data()), "Failed to enumerate GPUs");
            for (const auto device : devices)
            {
                std::uint32_t familyCount = 0;
                vkGetPhysicalDeviceQueueFamilyProperties(device, &familyCount, nullptr);
                std::vector<VkQueueFamilyProperties> families(familyCount);
                vkGetPhysicalDeviceQueueFamilyProperties(device, &familyCount, families.data());
                std::uint32_t extensionCount = 0;
                Check(vkEnumerateDeviceExtensionProperties(device, nullptr, &extensionCount, nullptr), "Failed to enumerate device extensions");
                std::vector<VkExtensionProperties> extensions(extensionCount);
                Check(vkEnumerateDeviceExtensionProperties(device, nullptr, &extensionCount, extensions.data()), "Failed to enumerate device extensions");
                const bool hasSwapchain = std::any_of(extensions.begin(), extensions.end(), [](const auto& extension)
                {
                    return std::string(extension.extensionName) == VK_KHR_SWAPCHAIN_EXTENSION_NAME;
                });
                if (!hasSwapchain) continue;
                for (std::uint32_t family = 0; family < familyCount; ++family)
                {
                    VkBool32 supported = VK_FALSE;
                    Check(vkGetPhysicalDeviceSurfaceSupportKHR(device, family, m_surface, &supported), "Failed to check surface support");
                    if ((families[family].queueFlags & VK_QUEUE_GRAPHICS_BIT) && supported)
                    {
                        m_physicalDevice = device;
                        m_queueFamily = family;
                        break;
                    }
                }
                if (m_physicalDevice) break;
            }
            if (!m_physicalDevice)
                throw std::runtime_error("No Vulkan GPU supports graphics and presentation to this window");

            const float priority = 1.0f;
            VkDeviceQueueCreateInfo queueInfo{VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO};
            queueInfo.queueFamilyIndex = m_queueFamily;
            queueInfo.queueCount = 1;
            queueInfo.pQueuePriorities = &priority;
            const char* extensions[] = {VK_KHR_SWAPCHAIN_EXTENSION_NAME};
            VkDeviceCreateInfo info{VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO};
            info.queueCreateInfoCount = 1;
            info.pQueueCreateInfos = &queueInfo;
            info.enabledExtensionCount = 1;
            info.ppEnabledExtensionNames = extensions;
            Check(vkCreateDevice(m_physicalDevice, &info, nullptr, &m_device), "Failed to create Vulkan device");
            vkGetDeviceQueue(m_device, m_queueFamily, 0, &m_queue);
        }

        void CreateCommands()
        {
            VkCommandPoolCreateInfo poolInfo{VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO};
            poolInfo.flags = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT;
            poolInfo.queueFamilyIndex = m_queueFamily;
            Check(vkCreateCommandPool(m_device, &poolInfo, nullptr, &m_commandPool), "Failed to create command pool");
            VkCommandBufferAllocateInfo allocation{VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO};
            allocation.commandPool = m_commandPool;
            allocation.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
            allocation.commandBufferCount = 1;
            Check(vkAllocateCommandBuffers(m_device, &allocation, &m_commandBuffer), "Failed to allocate command buffer");
            VkSemaphoreCreateInfo semaphoreInfo{VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO};
            Check(vkCreateSemaphore(m_device, &semaphoreInfo, nullptr, &m_imageAvailable), "Failed to create semaphore");
            VkFenceCreateInfo fenceInfo{VK_STRUCTURE_TYPE_FENCE_CREATE_INFO};
            fenceInfo.flags = VK_FENCE_CREATE_SIGNALED_BIT;
            Check(vkCreateFence(m_device, &fenceInfo, nullptr, &m_fence), "Failed to create fence");
        }

        VkShaderModule CreateShader(const wchar_t* name)
        {
            const auto code = ReadShader(name);
            VkShaderModuleCreateInfo info{VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO};
            info.codeSize = code.size() * sizeof(std::uint32_t);
            info.pCode = code.data();
            VkShaderModule shader = VK_NULL_HANDLE;
            Check(vkCreateShaderModule(m_device, &info, nullptr, &shader), "Failed to create shader module");
            return shader;
        }

        void CreateSwapchain();
        void CreatePipeline();
        void CleanupSwapchain() noexcept;
        void DrawFrame();

        HWND m_window = nullptr;
        VkInstance m_instance = VK_NULL_HANDLE;
        VkSurfaceKHR m_surface = VK_NULL_HANDLE;
        VkPhysicalDevice m_physicalDevice = VK_NULL_HANDLE;
        VkDevice m_device = VK_NULL_HANDLE;
        std::uint32_t m_queueFamily = 0;
        VkQueue m_queue = VK_NULL_HANDLE;
        VkSwapchainKHR m_swapchain = VK_NULL_HANDLE;
        VkFormat m_format = VK_FORMAT_UNDEFINED;
        VkExtent2D m_extent = {};
        std::vector<VkImageView> m_imageViews;
        std::vector<VkFramebuffer> m_framebuffers;
        std::vector<VkSemaphore> m_renderFinished;
        VkRenderPass m_renderPass = VK_NULL_HANDLE;
        VkPipelineLayout m_pipelineLayout = VK_NULL_HANDLE;
        VkPipeline m_pipeline = VK_NULL_HANDLE;
        VkCommandPool m_commandPool = VK_NULL_HANDLE;
        VkCommandBuffer m_commandBuffer = VK_NULL_HANDLE;
        VkSemaphore m_imageAvailable = VK_NULL_HANDLE;
        VkFence m_fence = VK_NULL_HANDLE;
    };

    void Triangle::CreateSwapchain()
    {
        VkSurfaceCapabilitiesKHR capabilities = {};
        Check(vkGetPhysicalDeviceSurfaceCapabilitiesKHR(m_physicalDevice, m_surface, &capabilities), "Failed to query surface capabilities");
        std::uint32_t formatCount = 0;
        Check(vkGetPhysicalDeviceSurfaceFormatsKHR(m_physicalDevice, m_surface, &formatCount, nullptr), "Failed to query surface formats");
        if (!formatCount) throw std::runtime_error("No Vulkan surface formats available");
        std::vector<VkSurfaceFormatKHR> formats(formatCount);
        Check(vkGetPhysicalDeviceSurfaceFormatsKHR(m_physicalDevice, m_surface, &formatCount, formats.data()), "Failed to query surface formats");
        VkSurfaceFormatKHR chosen = formats.front();
        for (const auto& format : formats)
            if (format.format == VK_FORMAT_B8G8R8A8_UNORM && format.colorSpace == VK_COLOR_SPACE_SRGB_NONLINEAR_KHR)
                chosen = format;
        if (chosen.format == VK_FORMAT_UNDEFINED) chosen.format = VK_FORMAT_B8G8R8A8_UNORM;
        m_format = chosen.format;
        if (capabilities.currentExtent.width != (std::numeric_limits<std::uint32_t>::max)())
            m_extent = capabilities.currentExtent;
        else
        {
            RECT client = {};
            GetClientRect(m_window, &client);
            m_extent.width = std::clamp(static_cast<std::uint32_t>(client.right - client.left), capabilities.minImageExtent.width, capabilities.maxImageExtent.width);
            m_extent.height = std::clamp(static_cast<std::uint32_t>(client.bottom - client.top), capabilities.minImageExtent.height, capabilities.maxImageExtent.height);
        }
        std::uint32_t imageCount = capabilities.minImageCount + 1;
        if (capabilities.maxImageCount && imageCount > capabilities.maxImageCount) imageCount = capabilities.maxImageCount;
        VkCompositeAlphaFlagBitsKHR alpha = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR;
        const VkCompositeAlphaFlagBitsKHR alphaOptions[] = {VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR, VK_COMPOSITE_ALPHA_PRE_MULTIPLIED_BIT_KHR, VK_COMPOSITE_ALPHA_POST_MULTIPLIED_BIT_KHR, VK_COMPOSITE_ALPHA_INHERIT_BIT_KHR};
        for (auto option : alphaOptions)
            if (capabilities.supportedCompositeAlpha & option) { alpha = option; break; }
        VkSwapchainCreateInfoKHR info{VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR};
        info.surface = m_surface;
        info.minImageCount = imageCount;
        info.imageFormat = chosen.format;
        info.imageColorSpace = chosen.colorSpace;
        info.imageExtent = m_extent;
        info.imageArrayLayers = 1;
        info.imageUsage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT;
        info.imageSharingMode = VK_SHARING_MODE_EXCLUSIVE;
        info.preTransform = capabilities.currentTransform;
        info.compositeAlpha = alpha;
        info.presentMode = VK_PRESENT_MODE_FIFO_KHR;
        info.clipped = VK_TRUE;
        Check(vkCreateSwapchainKHR(m_device, &info, nullptr, &m_swapchain), "Failed to create swapchain");
        Check(vkGetSwapchainImagesKHR(m_device, m_swapchain, &imageCount, nullptr), "Failed to query swapchain images");
        std::vector<VkImage> images(imageCount);
        Check(vkGetSwapchainImagesKHR(m_device, m_swapchain, &imageCount, images.data()), "Failed to query swapchain images");
        for (auto image : images)
        {
            VkImageViewCreateInfo viewInfo{VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO};
            viewInfo.image = image;
            viewInfo.viewType = VK_IMAGE_VIEW_TYPE_2D;
            viewInfo.format = m_format;
            viewInfo.subresourceRange = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1};
            VkImageView view = VK_NULL_HANDLE;
            Check(vkCreateImageView(m_device, &viewInfo, nullptr, &view), "Failed to create image view");
            m_imageViews.push_back(view);
        }
        CreatePipeline();
        for (auto view : m_imageViews)
        {
            VkFramebufferCreateInfo framebufferInfo{VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO};
            framebufferInfo.renderPass = m_renderPass;
            framebufferInfo.attachmentCount = 1;
            framebufferInfo.pAttachments = &view;
            framebufferInfo.width = m_extent.width;
            framebufferInfo.height = m_extent.height;
            framebufferInfo.layers = 1;
            VkFramebuffer framebuffer = VK_NULL_HANDLE;
            Check(vkCreateFramebuffer(m_device, &framebufferInfo, nullptr, &framebuffer), "Failed to create framebuffer");
            m_framebuffers.push_back(framebuffer);
            VkSemaphoreCreateInfo semaphoreInfo{VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO};
            VkSemaphore semaphore = VK_NULL_HANDLE;
            Check(vkCreateSemaphore(m_device, &semaphoreInfo, nullptr, &semaphore), "Failed to create render semaphore");
            m_renderFinished.push_back(semaphore);
        }
    }

    void Triangle::CreatePipeline()
    {
        VkAttachmentDescription attachment = {};
        attachment.format = m_format;
        attachment.samples = VK_SAMPLE_COUNT_1_BIT;
        attachment.loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR;
        attachment.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
        attachment.stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE;
        attachment.stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
        attachment.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
        attachment.finalLayout = VK_IMAGE_LAYOUT_PRESENT_SRC_KHR;
        VkAttachmentReference reference{0, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL};
        VkSubpassDescription subpass = {};
        subpass.pipelineBindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS;
        subpass.colorAttachmentCount = 1;
        subpass.pColorAttachments = &reference;
        VkSubpassDependency dependency = {};
        dependency.srcSubpass = VK_SUBPASS_EXTERNAL;
        dependency.dstSubpass = 0;
        dependency.srcStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
        dependency.dstStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
        dependency.dstAccessMask = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT;
        VkRenderPassCreateInfo renderInfo{VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO};
        renderInfo.attachmentCount = 1;
        renderInfo.pAttachments = &attachment;
        renderInfo.subpassCount = 1;
        renderInfo.pSubpasses = &subpass;
        renderInfo.dependencyCount = 1;
        renderInfo.pDependencies = &dependency;
        Check(vkCreateRenderPass(m_device, &renderInfo, nullptr, &m_renderPass), "Failed to create render pass");
        VkPipelineLayoutCreateInfo layoutInfo{VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};
        Check(vkCreatePipelineLayout(m_device, &layoutInfo, nullptr, &m_pipelineLayout), "Failed to create pipeline layout");

        VkShaderModule vertex = CreateShader(L"triangle.vert.spv");
        VkShaderModule fragment = VK_NULL_HANDLE;
        try { fragment = CreateShader(L"triangle.frag.spv"); }
        catch (...) { vkDestroyShaderModule(m_device, vertex, nullptr); throw; }
        VkPipelineShaderStageCreateInfo stages[2] = {};
        stages[0].sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
        stages[0].stage = VK_SHADER_STAGE_VERTEX_BIT;
        stages[0].module = vertex;
        stages[0].pName = "main";
        stages[1].sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
        stages[1].stage = VK_SHADER_STAGE_FRAGMENT_BIT;
        stages[1].module = fragment;
        stages[1].pName = "main";
        VkPipelineVertexInputStateCreateInfo vertexInput{VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO};
        VkPipelineInputAssemblyStateCreateInfo assembly{VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO};
        assembly.topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
        VkViewport viewport{0.0f, 0.0f, static_cast<float>(m_extent.width), static_cast<float>(m_extent.height), 0.0f, 1.0f};
        VkRect2D scissor{{0, 0}, m_extent};
        VkPipelineViewportStateCreateInfo viewportInfo{VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO};
        viewportInfo.viewportCount = 1;
        viewportInfo.pViewports = &viewport;
        viewportInfo.scissorCount = 1;
        viewportInfo.pScissors = &scissor;
        VkPipelineRasterizationStateCreateInfo raster{VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO};
        raster.polygonMode = VK_POLYGON_MODE_FILL;
        raster.cullMode = VK_CULL_MODE_NONE;
        raster.frontFace = VK_FRONT_FACE_COUNTER_CLOCKWISE;
        raster.lineWidth = 1.0f;
        VkPipelineMultisampleStateCreateInfo multisample{VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO};
        multisample.rasterizationSamples = VK_SAMPLE_COUNT_1_BIT;
        VkPipelineColorBlendAttachmentState colorAttachment = {};
        colorAttachment.colorWriteMask = VK_COLOR_COMPONENT_R_BIT | VK_COLOR_COMPONENT_G_BIT | VK_COLOR_COMPONENT_B_BIT | VK_COLOR_COMPONENT_A_BIT;
        VkPipelineColorBlendStateCreateInfo blend{VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO};
        blend.attachmentCount = 1;
        blend.pAttachments = &colorAttachment;
        VkGraphicsPipelineCreateInfo pipelineInfo{VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO};
        pipelineInfo.stageCount = 2;
        pipelineInfo.pStages = stages;
        pipelineInfo.pVertexInputState = &vertexInput;
        pipelineInfo.pInputAssemblyState = &assembly;
        pipelineInfo.pViewportState = &viewportInfo;
        pipelineInfo.pRasterizationState = &raster;
        pipelineInfo.pMultisampleState = &multisample;
        pipelineInfo.pColorBlendState = &blend;
        pipelineInfo.layout = m_pipelineLayout;
        pipelineInfo.renderPass = m_renderPass;
        const VkResult result = vkCreateGraphicsPipelines(m_device, VK_NULL_HANDLE, 1, &pipelineInfo, nullptr, &m_pipeline);
        vkDestroyShaderModule(m_device, fragment, nullptr);
        vkDestroyShaderModule(m_device, vertex, nullptr);
        Check(result, "Failed to create graphics pipeline");
    }

    void Triangle::CleanupSwapchain() noexcept
    {
        for (auto semaphore : m_renderFinished) vkDestroySemaphore(m_device, semaphore, nullptr);
        m_renderFinished.clear();
        for (auto framebuffer : m_framebuffers) vkDestroyFramebuffer(m_device, framebuffer, nullptr);
        m_framebuffers.clear();
        if (m_pipeline) vkDestroyPipeline(m_device, m_pipeline, nullptr);
        if (m_pipelineLayout) vkDestroyPipelineLayout(m_device, m_pipelineLayout, nullptr);
        if (m_renderPass) vkDestroyRenderPass(m_device, m_renderPass, nullptr);
        m_pipeline = VK_NULL_HANDLE;
        m_pipelineLayout = VK_NULL_HANDLE;
        m_renderPass = VK_NULL_HANDLE;
        for (auto view : m_imageViews) vkDestroyImageView(m_device, view, nullptr);
        m_imageViews.clear();
        if (m_swapchain) vkDestroySwapchainKHR(m_device, m_swapchain, nullptr);
        m_swapchain = VK_NULL_HANDLE;
    }

    void Triangle::DrawFrame()
    {
        Check(vkWaitForFences(m_device, 1, &m_fence, VK_TRUE, UINT64_MAX), "Failed to wait for frame");
        std::uint32_t imageIndex = 0;
        const VkResult acquired = vkAcquireNextImageKHR(m_device, m_swapchain, UINT64_MAX, m_imageAvailable, VK_NULL_HANDLE, &imageIndex);
        if (acquired == VK_ERROR_OUT_OF_DATE_KHR)
        {
            Check(vkDeviceWaitIdle(m_device), "Failed to wait for device");
            CleanupSwapchain();
            CreateSwapchain();
            return;
        }
        if (acquired != VK_SUCCESS && acquired != VK_SUBOPTIMAL_KHR) Check(acquired, "Failed to acquire image");
        Check(vkResetFences(m_device, 1, &m_fence), "Failed to reset fence");
        Check(vkResetCommandBuffer(m_commandBuffer, 0), "Failed to reset command buffer");
        VkCommandBufferBeginInfo begin{VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO};
        Check(vkBeginCommandBuffer(m_commandBuffer, &begin), "Failed to begin command buffer");
        VkClearValue clear = {};
        clear.color = {{0.04f, 0.06f, 0.09f, 1.0f}};
        VkRenderPassBeginInfo render{VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO};
        render.renderPass = m_renderPass;
        render.framebuffer = m_framebuffers[imageIndex];
        render.renderArea = {{0, 0}, m_extent};
        render.clearValueCount = 1;
        render.pClearValues = &clear;
        vkCmdBeginRenderPass(m_commandBuffer, &render, VK_SUBPASS_CONTENTS_INLINE);
        vkCmdBindPipeline(m_commandBuffer, VK_PIPELINE_BIND_POINT_GRAPHICS, m_pipeline);
        vkCmdDraw(m_commandBuffer, 3, 1, 0, 0);
        vkCmdEndRenderPass(m_commandBuffer);
        Check(vkEndCommandBuffer(m_commandBuffer), "Failed to record command buffer");
        const VkPipelineStageFlags waitStage = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
        VkSubmitInfo submit{VK_STRUCTURE_TYPE_SUBMIT_INFO};
        submit.waitSemaphoreCount = 1;
        submit.pWaitSemaphores = &m_imageAvailable;
        submit.pWaitDstStageMask = &waitStage;
        submit.commandBufferCount = 1;
        submit.pCommandBuffers = &m_commandBuffer;
        submit.signalSemaphoreCount = 1;
        submit.pSignalSemaphores = &m_renderFinished[imageIndex];
        Check(vkQueueSubmit(m_queue, 1, &submit, m_fence), "Failed to submit frame");
        VkPresentInfoKHR present{VK_STRUCTURE_TYPE_PRESENT_INFO_KHR};
        present.waitSemaphoreCount = 1;
        present.pWaitSemaphores = &m_renderFinished[imageIndex];
        present.swapchainCount = 1;
        present.pSwapchains = &m_swapchain;
        present.pImageIndices = &imageIndex;
        const VkResult result = vkQueuePresentKHR(m_queue, &present);
        if (result == VK_ERROR_OUT_OF_DATE_KHR || result == VK_SUBOPTIMAL_KHR || acquired == VK_SUBOPTIMAL_KHR)
        {
            Check(vkDeviceWaitIdle(m_device), "Failed to wait for device");
            CleanupSwapchain();
            CreateSwapchain();
        }
        else Check(result, "Failed to present frame");
    }
}

int WINAPI wWinMain(HINSTANCE instance, HINSTANCE, PWSTR, int showCommand)
{
    try
    {
        Triangle triangle;
        triangle.Run(instance, showCommand);
        return 0;
    }
    catch (const std::exception& error)
    {
        MessageBoxA(nullptr, error.what(), "Vulkan Triangle", MB_OK | MB_ICONERROR);
        return 1;
    }
}