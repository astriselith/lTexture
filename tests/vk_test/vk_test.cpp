#define VULKAN_HPP_NO_STRUCT_CONSTRUCTORS
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_raii.hpp>

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#include <GLFW/glfw3native.h>

#include <cstdio>
#include <cstring>
#include <cstdint>
#include <cmath>
#include <vector>
#include <array>
#include <fstream>
#include <chrono>
#include <stdexcept>
#include <string>
#include <utility>
#include <memory>

#include "Math.hpp"
#include "Vector2.hpp"
#include "Vector3.hpp"
#include "Vector4.hpp"
#include "Matrix4.hpp"
#include "Quaternion.hpp"

#include "Vertex.hpp"
#include "Mesh.hpp"
#include "Transform.hpp"
#include "Shape.hpp"
#include "primitive/Cube.hpp"
#include "primitive/Sphere.hpp"
#include "primitive/Plane.hpp"
#include "primitive/Triangle.hpp"

#include "PixelFormat.hpp"
#include "Pixel.hpp"
#include "Texel.hpp"
#include "Image.hpp"
#include "Sampler.hpp"
#include "Texture.hpp"
#include "ImageFile.hpp"

constexpr uint32_t WIDTH = 800;
constexpr uint32_t HEIGHT = 600;
constexpr int MAX_FRAMES_IN_FLIGHT = 2;

struct VkVertex
{
    float pos[3];
    float normal[3];
    float uv[2];
    float color[3];

    static vk::VertexInputBindingDescription binding()
    {
        return vk::VertexInputBindingDescription{
            .binding = 0,
            .stride = sizeof(VkVertex),
            .inputRate = vk::VertexInputRate::eVertex};
    }

    static std::array<vk::VertexInputAttributeDescription, 4> attributes()
    {
        std::array<vk::VertexInputAttributeDescription, 4> a{};
        a[0] = {.location = 0, .binding = 0, .format = vk::Format::eR32G32B32Sfloat, .offset = offsetof(VkVertex, pos)};
        a[1] = {.location = 1, .binding = 0, .format = vk::Format::eR32G32B32Sfloat, .offset = offsetof(VkVertex, normal)};
        a[2] = {.location = 2, .binding = 0, .format = vk::Format::eR32G32Sfloat, .offset = offsetof(VkVertex, uv)};
        a[3] = {.location = 3, .binding = 0, .format = vk::Format::eR32G32B32Sfloat, .offset = offsetof(VkVertex, color)};
        return a;
    }
};

struct SceneUBO
{
    alignas(16) float view[16];
    alignas(16) float proj[16];
};

struct ObjectUBO
{
    alignas(16) float model[16];
};

static std::vector<VkVertex> convertVertices(const std::vector<Vertex> &src)
{
    std::vector<VkVertex> out(src.size());
    for (size_t i = 0; i < src.size(); ++i)
    {
        out[i].pos[0] = static_cast<float>(src[i].position.x);
        out[i].pos[1] = static_cast<float>(src[i].position.y);
        out[i].pos[2] = static_cast<float>(src[i].position.z);
        out[i].normal[0] = static_cast<float>(src[i].normal.x);
        out[i].normal[1] = static_cast<float>(src[i].normal.y);
        out[i].normal[2] = static_cast<float>(src[i].normal.z);
        out[i].uv[0] = static_cast<float>(src[i].uv.x);
        out[i].uv[1] = static_cast<float>(src[i].uv.y);
        out[i].color[0] = static_cast<float>(src[i].color.x);
        out[i].color[1] = static_cast<float>(src[i].color.y);
        out[i].color[2] = static_cast<float>(src[i].color.z);
    }
    return out;
}

static void mat4ToFloat(const Matrix4 &m, float out[16])
{
    double tmp[16];
    Matrix4::_toArray(m, tmp);
    for (int i = 0; i < 16; ++i)
        out[i] = static_cast<float>(tmp[i]);
}

struct Drawable
{
    Mesh mesh;

    vk::raii::Buffer vertexBuffer{nullptr};
    vk::raii::DeviceMemory vertexBufferMemory{nullptr};

    vk::raii::Buffer indexBuffer{nullptr};
    vk::raii::DeviceMemory indexBufferMemory{nullptr};

    uint32_t indexCount = 0;

    std::vector<vk::raii::Buffer> objectUboBuffers;
    std::vector<vk::raii::DeviceMemory> objectUboMemory;
    std::vector<void *> objectUboMapped;

    std::vector<vk::raii::DescriptorSet> descriptorSets;
};

class VulkanApp
{
public:
    ~VulkanApp()
    {
        if (static_cast<VkDevice>(*device) != VK_NULL_HANDLE)
        {
            VkResult result = vkDeviceWaitIdle(static_cast<VkDevice>(*device));
            if (result != VK_SUCCESS)
                std::fprintf(stderr, "vkDeviceWaitIdle falhou durante a limpeza: %d\n", result);
        }

        if (window)
        {
            glfwDestroyWindow(window);
            glfwTerminate();
        }
    }

    void run()
    {
        initWindow();
        initVulkan();
        mainLoop();
    }

private:
    GLFWwindow *window = nullptr;

    vk::raii::Context context;
    vk::raii::Instance instance{nullptr};
    vk::raii::DebugUtilsMessengerEXT debugMessenger{nullptr};
    vk::raii::SurfaceKHR surface{nullptr};
    vk::raii::PhysicalDevice physicalDevice{nullptr};
    vk::raii::Device device{nullptr};
    vk::raii::Queue graphicsQueue{nullptr};
    vk::raii::Queue presentQueue{nullptr};

    vk::raii::SwapchainKHR swapChain{nullptr};
    std::vector<vk::Image> swapChainImages;
    vk::Format swapChainImageFormat = vk::Format::eUndefined;
    vk::Extent2D swapChainExtent;
    std::vector<vk::raii::ImageView> swapChainImageViews;

    vk::raii::Image depthImage{nullptr};
    vk::raii::DeviceMemory depthImageMemory{nullptr};
    vk::raii::ImageView depthImageView{nullptr};
    vk::Format depthFormat = vk::Format::eD32Sfloat;

    vk::raii::RenderPass renderPass{nullptr};

    vk::raii::DescriptorSetLayout sceneSetLayout{nullptr};
    vk::raii::DescriptorSetLayout objectSetLayout{nullptr};
    vk::raii::DescriptorSetLayout textureSetLayout{nullptr};

    vk::raii::PipelineLayout pipelineLayout{nullptr};
    vk::raii::Pipeline graphicsPipeline{nullptr};

    std::vector<vk::raii::Framebuffer> swapChainFramebuffers;

    vk::raii::CommandPool commandPool{nullptr};
    std::vector<vk::raii::CommandBuffer> commandBuffers;

    vk::raii::DescriptorPool descriptorPool{nullptr};

    std::unique_ptr<Drawable> sphere;

    std::vector<vk::raii::Buffer> sceneUboBuffers;
    std::vector<vk::raii::DeviceMemory> sceneUboMemory;
    std::vector<void *> sceneUboMapped;

    std::vector<vk::raii::DescriptorSet> sceneDescriptorSets;

    vk::raii::Image textureImage{nullptr};
    vk::raii::DeviceMemory textureImageMemory{nullptr};
    vk::raii::ImageView textureImageView{nullptr};
    vk::raii::Sampler textureSampler{nullptr};
    vk::raii::DescriptorSet textureDescriptorSet{nullptr};

    std::vector<vk::raii::Semaphore> imageAvailableSemaphores;
    std::vector<vk::raii::Semaphore> renderFinishedSemaphores;
    std::vector<vk::raii::Fence> inFlightFences;

    uint32_t currentFrame = 0;
    uint32_t queueFamilyIndex = 0;

    void initWindow()
    {
        glfwInit();
        glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
        window = glfwCreateWindow(WIDTH, HEIGHT, "Vulkan + Texture", nullptr, nullptr);
    }

    void initVulkan()
    {
        sphere = std::make_unique<Drawable>();
        sphere->mesh = Sphere{Vector3::zero(), 1.0}.mesh(32, 64);

        createInstance();
        setupDebugMessenger();
        createSurface();
        pickPhysicalDevice();
        createLogicalDevice();
        createSwapChain();
        createImageViews();
        createDepthResources();
        createRenderPass();
        createDescriptorSetLayouts();
        createGraphicsPipeline();
        createFramebuffers();
        createCommandPool();

        createDrawable(*sphere);

        createSceneUniformBuffers();
        createObjectUniformBuffers(*sphere);

        createTextureImage();
        createTextureImageView();
        createTextureSampler();

        createDescriptorPool();
        createSceneDescriptorSets();
        createObjectDescriptorSets(*sphere);
        createTextureDescriptorSet();

        createCommandBuffers();
        createSyncObjects();
    }

    void createInstance()
    {
        vk::ApplicationInfo appInfo{
            .pApplicationName = "VulkanTest",
            .apiVersion = vk::makeApiVersion(1, 2, 0, 0)};

        uint32_t glfwCount = 0;
        const char **glfwExts = glfwGetRequiredInstanceExtensions(&glfwCount);
        std::vector<const char *> exts(glfwExts, glfwExts + glfwCount);
        exts.push_back(vk::EXTDebugUtilsExtensionName);

        const char *layers[] = {"VK_LAYER_KHRONOS_validation"};
        bool useValidation = validationLayerSupported();

        vk::InstanceCreateInfo ci{
            .pApplicationInfo = &appInfo,
            .enabledLayerCount = useValidation ? 1u : 0u,
            .ppEnabledLayerNames = useValidation ? layers : nullptr,
            .enabledExtensionCount = (uint32_t)exts.size(),
            .ppEnabledExtensionNames = exts.data()};

        instance = vk::raii::Instance{context, ci};
    }

    static bool validationLayerSupported()
    {
        auto layers = vk::enumerateInstanceLayerProperties();
        for (const auto &l : layers)
            if (std::strcmp(l.layerName, "VK_LAYER_KHRONOS_validation") == 0)
                return true;
        return false;
    }

    void setupDebugMessenger()
    {
        if (!validationLayerSupported())
            return;

        vk::DebugUtilsMessengerCreateInfoEXT ci{
            .messageSeverity =
                vk::DebugUtilsMessageSeverityFlagBitsEXT::eWarning |
                vk::DebugUtilsMessageSeverityFlagBitsEXT::eError,
            .messageType =
                vk::DebugUtilsMessageTypeFlagBitsEXT::eGeneral |
                vk::DebugUtilsMessageTypeFlagBitsEXT::eValidation |
                vk::DebugUtilsMessageTypeFlagBitsEXT::ePerformance,
            .pfnUserCallback = debugCallback};

        debugMessenger = instance.createDebugUtilsMessengerEXT(ci);
    }

    static VKAPI_ATTR vk::Bool32 VKAPI_CALL debugCallback(
        vk::DebugUtilsMessageSeverityFlagBitsEXT severity,
        vk::DebugUtilsMessageTypeFlagsEXT,
        const vk::DebugUtilsMessengerCallbackDataEXT *data,
        void *)
    {
        if (severity >= vk::DebugUtilsMessageSeverityFlagBitsEXT::eWarning)
            std::fprintf(stderr, "[Vulkan] %s\n", data->pMessage);
        return vk::False;
    }

    void createSurface()
    {
        VkSurfaceKHR rawSurface;
        if (glfwCreateWindowSurface(*instance, window, nullptr, &rawSurface) != VK_SUCCESS)
            throw std::runtime_error("glfwCreateWindowSurface falhou");
        surface = vk::raii::SurfaceKHR{instance, rawSurface};
    }

    void pickPhysicalDevice()
    {
        auto devices = instance.enumeratePhysicalDevices();
        if (devices.empty())
            throw std::runtime_error("Sem GPU Vulkan");
        physicalDevice = devices[0];

        auto qs = physicalDevice.getQueueFamilyProperties();
        for (uint32_t i = 0; i < qs.size(); ++i)
        {
            if ((qs[i].queueFlags & vk::QueueFlagBits::eGraphics) &&
                physicalDevice.getSurfaceSupportKHR(i, *surface))
            {
                queueFamilyIndex = i;
                return;
            }
        }
        throw std::runtime_error("Sem fila gráfica com present");
    }

    void createLogicalDevice()
    {
        float prio = 1.0f;
        vk::DeviceQueueCreateInfo qci{
            .queueFamilyIndex = queueFamilyIndex,
            .queueCount = 1,
            .pQueuePriorities = &prio};

        const char *exts[] = {vk::KHRSwapchainExtensionName};

        vk::DeviceCreateInfo ci{
            .queueCreateInfoCount = 1,
            .pQueueCreateInfos = &qci,
            .enabledExtensionCount = 1,
            .ppEnabledExtensionNames = exts};

        device = vk::raii::Device{physicalDevice, ci};
        graphicsQueue = vk::raii::Queue{device, queueFamilyIndex, 0};
        presentQueue = vk::raii::Queue{device, queueFamilyIndex, 0};
    }

    void createSwapChain()
    {
        auto caps = physicalDevice.getSurfaceCapabilitiesKHR(*surface);
        auto formats = physicalDevice.getSurfaceFormatsKHR(*surface);

        vk::SurfaceFormatKHR chosen = formats[0];
        for (auto &f : formats)
        {
            if (f.format == vk::Format::eB8G8R8A8Srgb &&
                f.colorSpace == vk::ColorSpaceKHR::eSrgbNonlinear)
            {
                chosen = f;
                break;
            }
        }

        swapChainImageFormat = chosen.format;
        swapChainExtent = caps.currentExtent;
        if (swapChainExtent.width == UINT32_MAX)
            swapChainExtent = vk::Extent2D{WIDTH, HEIGHT};

        uint32_t imgCount = caps.minImageCount + 1;
        if (caps.maxImageCount > 0 && imgCount > caps.maxImageCount)
            imgCount = caps.maxImageCount;

        vk::SwapchainCreateInfoKHR ci{
            .surface = *surface,
            .minImageCount = imgCount,
            .imageFormat = chosen.format,
            .imageColorSpace = chosen.colorSpace,
            .imageExtent = swapChainExtent,
            .imageArrayLayers = 1,
            .imageUsage = vk::ImageUsageFlagBits::eColorAttachment,
            .imageSharingMode = vk::SharingMode::eExclusive,
            .preTransform = caps.currentTransform,
            .compositeAlpha = vk::CompositeAlphaFlagBitsKHR::eOpaque,
            .presentMode = vk::PresentModeKHR::eFifo,
            .clipped = vk::True};

        swapChain = vk::raii::SwapchainKHR{device, ci};
        swapChainImages = swapChain.getImages();
    }

    void createImageViews()
    {
        for (auto img : swapChainImages)
        {
            vk::ImageViewCreateInfo ci{
                .image = img,
                .viewType = vk::ImageViewType::e2D,
                .format = swapChainImageFormat,
                .subresourceRange = {vk::ImageAspectFlagBits::eColor, 0, 1, 0, 1}};
            swapChainImageViews.emplace_back(device, ci);
        }
    }

    vk::Format findDepthFormat()
    {
        vk::Format candidates[] = {
            vk::Format::eD32Sfloat,
            vk::Format::eD32SfloatS8Uint,
            vk::Format::eD24UnormS8Uint};
        for (vk::Format f : candidates)
        {
            auto props = physicalDevice.getFormatProperties(f);
            if (props.optimalTilingFeatures & vk::FormatFeatureFlagBits::eDepthStencilAttachment)
                return f;
        }
        throw std::runtime_error("Sem depth format disponível");
    }

    uint32_t findMemoryType(uint32_t filter, vk::MemoryPropertyFlags props)
    {
        auto mem = physicalDevice.getMemoryProperties();
        for (uint32_t i = 0; i < mem.memoryTypeCount; ++i)
        {
            if ((filter & (1 << i)) &&
                (mem.memoryTypes[i].propertyFlags & props) == props)
                return i;
        }
        throw std::runtime_error("Memory type não encontrado");
    }

    void createDepthResources()
    {
        depthFormat = findDepthFormat();

        vk::ImageCreateInfo ci{
            .imageType = vk::ImageType::e2D,
            .format = depthFormat,
            .extent = {swapChainExtent.width, swapChainExtent.height, 1},
            .mipLevels = 1,
            .arrayLayers = 1,
            .samples = vk::SampleCountFlagBits::e1,
            .tiling = vk::ImageTiling::eOptimal,
            .usage = vk::ImageUsageFlagBits::eDepthStencilAttachment,
            .sharingMode = vk::SharingMode::eExclusive,
            .initialLayout = vk::ImageLayout::eUndefined};

        depthImage = vk::raii::Image{device, ci};

        auto req = depthImage.getMemoryRequirements();
        vk::MemoryAllocateInfo ai{
            .allocationSize = req.size,
            .memoryTypeIndex = findMemoryType(req.memoryTypeBits,
                                              vk::MemoryPropertyFlagBits::eDeviceLocal)};
        depthImageMemory = vk::raii::DeviceMemory{device, ai};
        depthImage.bindMemory(*depthImageMemory, 0);

        vk::ImageViewCreateInfo vci{
            .image = *depthImage,
            .viewType = vk::ImageViewType::e2D,
            .format = depthFormat,
            .subresourceRange = {vk::ImageAspectFlagBits::eDepth, 0, 1, 0, 1}};
        depthImageView = vk::raii::ImageView{device, vci};
    }

    void createRenderPass()
    {
        vk::AttachmentDescription color{
            .format = swapChainImageFormat,
            .samples = vk::SampleCountFlagBits::e1,
            .loadOp = vk::AttachmentLoadOp::eClear,
            .storeOp = vk::AttachmentStoreOp::eStore,
            .stencilLoadOp = vk::AttachmentLoadOp::eDontCare,
            .stencilStoreOp = vk::AttachmentStoreOp::eDontCare,
            .initialLayout = vk::ImageLayout::eUndefined,
            .finalLayout = vk::ImageLayout::ePresentSrcKHR};

        vk::AttachmentDescription depth{
            .format = depthFormat,
            .samples = vk::SampleCountFlagBits::e1,
            .loadOp = vk::AttachmentLoadOp::eClear,
            .storeOp = vk::AttachmentStoreOp::eDontCare,
            .stencilLoadOp = vk::AttachmentLoadOp::eDontCare,
            .stencilStoreOp = vk::AttachmentStoreOp::eDontCare,
            .initialLayout = vk::ImageLayout::eUndefined,
            .finalLayout = vk::ImageLayout::eDepthStencilAttachmentOptimal};

        vk::AttachmentReference colorRef{
            .attachment = 0, .layout = vk::ImageLayout::eColorAttachmentOptimal};
        vk::AttachmentReference depthRef{
            .attachment = 1, .layout = vk::ImageLayout::eDepthStencilAttachmentOptimal};

        vk::SubpassDescription subpass{
            .pipelineBindPoint = vk::PipelineBindPoint::eGraphics,
            .colorAttachmentCount = 1,
            .pColorAttachments = &colorRef,
            .pDepthStencilAttachment = &depthRef};

        vk::SubpassDependency dep{
            .srcSubpass = VK_SUBPASS_EXTERNAL,
            .dstSubpass = 0,
            .srcStageMask = vk::PipelineStageFlagBits::eColorAttachmentOutput |
                            vk::PipelineStageFlagBits::eEarlyFragmentTests,
            .dstStageMask = vk::PipelineStageFlagBits::eColorAttachmentOutput |
                            vk::PipelineStageFlagBits::eEarlyFragmentTests,
            .dstAccessMask = vk::AccessFlagBits::eColorAttachmentWrite |
                             vk::AccessFlagBits::eDepthStencilAttachmentWrite};

        std::array<vk::AttachmentDescription, 2> atts = {color, depth};

        vk::RenderPassCreateInfo ci{
            .attachmentCount = (uint32_t)atts.size(),
            .pAttachments = atts.data(),
            .subpassCount = 1,
            .pSubpasses = &subpass,
            .dependencyCount = 1,
            .pDependencies = &dep};

        renderPass = vk::raii::RenderPass{device, ci};
    }

    void createDescriptorSetLayouts()
    {
        {
            vk::DescriptorSetLayoutBinding binding{
                .binding = 0,
                .descriptorType = vk::DescriptorType::eUniformBuffer,
                .descriptorCount = 1,
                .stageFlags = vk::ShaderStageFlagBits::eVertex};

            vk::DescriptorSetLayoutCreateInfo ci{
                .bindingCount = 1, .pBindings = &binding};

            sceneSetLayout = vk::raii::DescriptorSetLayout{device, ci};
        }

        {
            vk::DescriptorSetLayoutBinding binding{
                .binding = 0,
                .descriptorType = vk::DescriptorType::eUniformBuffer,
                .descriptorCount = 1,
                .stageFlags = vk::ShaderStageFlagBits::eVertex};

            vk::DescriptorSetLayoutCreateInfo ci{
                .bindingCount = 1, .pBindings = &binding};

            objectSetLayout = vk::raii::DescriptorSetLayout{device, ci};
        }

        {
            std::array<vk::DescriptorSetLayoutBinding, 2> bindings = {{{.binding = 0,
                                                                        .descriptorType = vk::DescriptorType::eSampledImage,
                                                                        .descriptorCount = 1,
                                                                        .stageFlags = vk::ShaderStageFlagBits::eFragment},
                                                                       {.binding = 1,
                                                                        .descriptorType = vk::DescriptorType::eSampler,
                                                                        .descriptorCount = 1,
                                                                        .stageFlags = vk::ShaderStageFlagBits::eFragment}}};

            vk::DescriptorSetLayoutCreateInfo ci{
                .bindingCount = (uint32_t)bindings.size(),
                .pBindings = bindings.data()};

            textureSetLayout = vk::raii::DescriptorSetLayout{device, ci};
        }
    }

    vk::raii::ShaderModule createShaderModule(const std::vector<char> &code)
    {
        vk::ShaderModuleCreateInfo ci{
            .codeSize = code.size(),
            .pCode = reinterpret_cast<const uint32_t *>(code.data())};
        return vk::raii::ShaderModule{device, ci};
    }

    static std::vector<char> readFile(const char *path)
    {
        std::ifstream f(path, std::ios::ate | std::ios::binary);
        if (!f.is_open())
            throw std::runtime_error(std::string("não abriu ") + path);
        size_t size = (size_t)f.tellg();
        std::vector<char> buf(size);
        f.seekg(0);
        f.read(buf.data(), size);
        return buf;
    }

    void createGraphicsPipeline()
    {
        auto vertCode = readFile("shaders/shader.vert.spv");
        auto fragCode = readFile("shaders/shader.frag.spv");

        vk::raii::ShaderModule vert = createShaderModule(vertCode);
        vk::raii::ShaderModule frag = createShaderModule(fragCode);

        std::array<vk::PipelineShaderStageCreateInfo, 2> stages = {{{.stage = vk::ShaderStageFlagBits::eVertex, .module = *vert, .pName = "vertexMain"},
                                                                    {.stage = vk::ShaderStageFlagBits::eFragment, .module = *frag, .pName = "fragmentMain"}}};

        auto binding = VkVertex::binding();
        auto attrs = VkVertex::attributes();

        vk::PipelineVertexInputStateCreateInfo vi{
            .vertexBindingDescriptionCount = 1,
            .pVertexBindingDescriptions = &binding,
            .vertexAttributeDescriptionCount = (uint32_t)attrs.size(),
            .pVertexAttributeDescriptions = attrs.data()};

        vk::PipelineInputAssemblyStateCreateInfo ia{
            .topology = vk::PrimitiveTopology::eTriangleList};

        vk::PipelineViewportStateCreateInfo vp{
            .viewportCount = 1, .scissorCount = 1};

        vk::PipelineRasterizationStateCreateInfo rast{
            .polygonMode = vk::PolygonMode::eFill,
            .cullMode = vk::CullModeFlagBits::eNone,
            .frontFace = vk::FrontFace::eCounterClockwise,
            .lineWidth = 1.0f};

        vk::PipelineMultisampleStateCreateInfo ms{
            .rasterizationSamples = vk::SampleCountFlagBits::e1};

        vk::PipelineDepthStencilStateCreateInfo ds{
            .depthTestEnable = vk::True,
            .depthWriteEnable = vk::True,
            .depthCompareOp = vk::CompareOp::eLess,
            .depthBoundsTestEnable = vk::False,
            .stencilTestEnable = vk::False};

        vk::PipelineColorBlendAttachmentState blend{
            .colorWriteMask = vk::ColorComponentFlagBits::eR |
                              vk::ColorComponentFlagBits::eG |
                              vk::ColorComponentFlagBits::eB |
                              vk::ColorComponentFlagBits::eA};

        vk::PipelineColorBlendStateCreateInfo cb{
            .attachmentCount = 1, .pAttachments = &blend};

        std::array<vk::DynamicState, 2> dynStates = {
            vk::DynamicState::eViewport, vk::DynamicState::eScissor};
        vk::PipelineDynamicStateCreateInfo dyn{
            .dynamicStateCount = (uint32_t)dynStates.size(),
            .pDynamicStates = dynStates.data()};

        std::array<vk::DescriptorSetLayout, 3> setLayouts = {
            *sceneSetLayout,
            *objectSetLayout,
            *textureSetLayout};

        vk::PipelineLayoutCreateInfo plci{
            .setLayoutCount = (uint32_t)setLayouts.size(),
            .pSetLayouts = setLayouts.data()};

        pipelineLayout = vk::raii::PipelineLayout{device, plci};

        vk::GraphicsPipelineCreateInfo ci{
            .stageCount = (uint32_t)stages.size(),
            .pStages = stages.data(),
            .pVertexInputState = &vi,
            .pInputAssemblyState = &ia,
            .pViewportState = &vp,
            .pRasterizationState = &rast,
            .pMultisampleState = &ms,
            .pDepthStencilState = &ds,
            .pColorBlendState = &cb,
            .pDynamicState = &dyn,
            .layout = *pipelineLayout,
            .renderPass = *renderPass,
            .subpass = 0};

        graphicsPipeline = vk::raii::Pipeline{device, nullptr, ci};
    }

    void createFramebuffers()
    {
        for (const auto &iv : swapChainImageViews)
        {
            std::array<vk::ImageView, 2> atts = {*iv, *depthImageView};

            vk::FramebufferCreateInfo ci{
                .renderPass = *renderPass,
                .attachmentCount = (uint32_t)atts.size(),
                .pAttachments = atts.data(),
                .width = swapChainExtent.width,
                .height = swapChainExtent.height,
                .layers = 1};

            swapChainFramebuffers.emplace_back(device, ci);
        }
    }

    void createCommandPool()
    {
        vk::CommandPoolCreateInfo ci{
            .flags = vk::CommandPoolCreateFlagBits::eResetCommandBuffer,
            .queueFamilyIndex = queueFamilyIndex};
        commandPool = vk::raii::CommandPool{device, ci};
    }

    vk::raii::CommandBuffer beginSingleTimeCommands()
    {
        vk::CommandBufferAllocateInfo ai{
            .commandPool = *commandPool,
            .level = vk::CommandBufferLevel::ePrimary,
            .commandBufferCount = 1};

        vk::raii::CommandBuffers cmds{device, ai};
        cmds[0].begin({.flags = vk::CommandBufferUsageFlagBits::eOneTimeSubmit});
        return std::move(cmds[0]);
    }

    void endSingleTimeCommands(vk::raii::CommandBuffer &cmd)
    {
        cmd.end();

        vk::SubmitInfo si{
            .commandBufferCount = 1,
            .pCommandBuffers = &*cmd};

        graphicsQueue.submit(si, nullptr);
        graphicsQueue.waitIdle();
    }

    void transitionImageLayout(vk::Image image, vk::ImageLayout oldLayout,
                               vk::ImageLayout newLayout)
    {
        auto cmd = beginSingleTimeCommands();

        vk::ImageMemoryBarrier barrier{
            .oldLayout = oldLayout,
            .newLayout = newLayout,
            .srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
            .dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
            .image = image,
            .subresourceRange = {vk::ImageAspectFlagBits::eColor, 0, 1, 0, 1}};

        vk::PipelineStageFlags srcStage;
        vk::PipelineStageFlags dstStage;

        if (oldLayout == vk::ImageLayout::eUndefined &&
            newLayout == vk::ImageLayout::eTransferDstOptimal)
        {
            barrier.srcAccessMask = {};
            barrier.dstAccessMask = vk::AccessFlagBits::eTransferWrite;
            srcStage = vk::PipelineStageFlagBits::eTopOfPipe;
            dstStage = vk::PipelineStageFlagBits::eTransfer;
        }
        else if (oldLayout == vk::ImageLayout::eTransferDstOptimal &&
                 newLayout == vk::ImageLayout::eShaderReadOnlyOptimal)
        {
            barrier.srcAccessMask = vk::AccessFlagBits::eTransferWrite;
            barrier.dstAccessMask = vk::AccessFlagBits::eShaderRead;
            srcStage = vk::PipelineStageFlagBits::eTransfer;
            dstStage = vk::PipelineStageFlagBits::eFragmentShader;
        }
        else
        {
            throw std::runtime_error("Transição de layout não suportada");
        }

        cmd.pipelineBarrier(srcStage, dstStage, {}, {}, {}, barrier);

        endSingleTimeCommands(cmd);
    }

    void createDrawable(Drawable &d)
    {
        std::vector<VkVertex> verts = convertVertices(d.mesh.vertices);
        vk::DeviceSize vSize = sizeof(VkVertex) * verts.size();

        vk::BufferCreateInfo vbci{
            .size = vSize,
            .usage = vk::BufferUsageFlagBits::eVertexBuffer,
            .sharingMode = vk::SharingMode::eExclusive};
        d.vertexBuffer = vk::raii::Buffer{device, vbci};

        auto vreq = d.vertexBuffer.getMemoryRequirements();
        vk::MemoryAllocateInfo vmai{
            .allocationSize = vreq.size,
            .memoryTypeIndex = findMemoryType(vreq.memoryTypeBits,
                                              vk::MemoryPropertyFlagBits::eHostVisible |
                                                  vk::MemoryPropertyFlagBits::eHostCoherent)};
        d.vertexBufferMemory = vk::raii::DeviceMemory{device, vmai};
        d.vertexBuffer.bindMemory(*d.vertexBufferMemory, 0);

        void *vData = d.vertexBufferMemory.mapMemory(0, vSize);
        memcpy(vData, verts.data(), (size_t)vSize);
        d.vertexBufferMemory.unmapMemory();

        d.indexCount = (uint32_t)d.mesh.indices.size();
        vk::DeviceSize iSize = sizeof(uint32_t) * d.mesh.indices.size();

        vk::BufferCreateInfo ibci{
            .size = iSize,
            .usage = vk::BufferUsageFlagBits::eIndexBuffer,
            .sharingMode = vk::SharingMode::eExclusive};
        d.indexBuffer = vk::raii::Buffer{device, ibci};

        auto ireq = d.indexBuffer.getMemoryRequirements();
        vk::MemoryAllocateInfo imai{
            .allocationSize = ireq.size,
            .memoryTypeIndex = findMemoryType(ireq.memoryTypeBits,
                                              vk::MemoryPropertyFlagBits::eHostVisible |
                                                  vk::MemoryPropertyFlagBits::eHostCoherent)};
        d.indexBufferMemory = vk::raii::DeviceMemory{device, imai};
        d.indexBuffer.bindMemory(*d.indexBufferMemory, 0);

        void *iData = d.indexBufferMemory.mapMemory(0, iSize);
        memcpy(iData, d.mesh.indices.data(), (size_t)iSize);
        d.indexBufferMemory.unmapMemory();
    }

    void createSceneUniformBuffers()
    {
        vk::DeviceSize size = sizeof(SceneUBO);

        sceneUboBuffers.reserve(MAX_FRAMES_IN_FLIGHT);
        sceneUboMemory.reserve(MAX_FRAMES_IN_FLIGHT);
        sceneUboMapped.resize(MAX_FRAMES_IN_FLIGHT);

        for (int i = 0; i < MAX_FRAMES_IN_FLIGHT; ++i)
        {
            vk::BufferCreateInfo bci{
                .size = size,
                .usage = vk::BufferUsageFlagBits::eUniformBuffer,
                .sharingMode = vk::SharingMode::eExclusive};

            sceneUboBuffers.emplace_back(device, bci);

            auto req = sceneUboBuffers.back().getMemoryRequirements();
            vk::MemoryAllocateInfo mai{
                .allocationSize = req.size,
                .memoryTypeIndex = findMemoryType(req.memoryTypeBits,
                                                  vk::MemoryPropertyFlagBits::eHostVisible |
                                                      vk::MemoryPropertyFlagBits::eHostCoherent)};

            sceneUboMemory.emplace_back(device, mai);
            sceneUboBuffers.back().bindMemory(*sceneUboMemory.back(), 0);

            sceneUboMapped[i] = sceneUboMemory.back().mapMemory(0, size);
        }
    }

    void createObjectUniformBuffers(Drawable &d)
    {
        vk::DeviceSize size = sizeof(ObjectUBO);

        d.objectUboBuffers.reserve(MAX_FRAMES_IN_FLIGHT);
        d.objectUboMemory.reserve(MAX_FRAMES_IN_FLIGHT);
        d.objectUboMapped.resize(MAX_FRAMES_IN_FLIGHT);

        for (int i = 0; i < MAX_FRAMES_IN_FLIGHT; ++i)
        {
            vk::BufferCreateInfo bci{
                .size = size,
                .usage = vk::BufferUsageFlagBits::eUniformBuffer,
                .sharingMode = vk::SharingMode::eExclusive};
            d.objectUboBuffers.emplace_back(device, bci);

            auto req = d.objectUboBuffers.back().getMemoryRequirements();
            vk::MemoryAllocateInfo mai{
                .allocationSize = req.size,
                .memoryTypeIndex = findMemoryType(req.memoryTypeBits,
                                                  vk::MemoryPropertyFlagBits::eHostVisible |
                                                      vk::MemoryPropertyFlagBits::eHostCoherent)};

            d.objectUboMemory.emplace_back(device, mai);
            d.objectUboBuffers.back().bindMemory(*d.objectUboMemory.back(), 0);

            d.objectUboMapped[i] = d.objectUboMemory.back().mapMemory(0, size);
        }
    }

    void createTextureImage()
    {
        Image img = ImageFile::load("rem.raw", 447, 447, PixelFormat::RGBA8);

        vk::DeviceSize imageSize = (vk::DeviceSize)img.byteSize();

        vk::BufferCreateInfo stagingBci{
            .size = imageSize,
            .usage = vk::BufferUsageFlagBits::eTransferSrc,
            .sharingMode = vk::SharingMode::eExclusive};
        vk::raii::Buffer stagingBuffer{device, stagingBci};

        auto stagingReq = stagingBuffer.getMemoryRequirements();
        vk::MemoryAllocateInfo stagingMai{
            .allocationSize = stagingReq.size,
            .memoryTypeIndex = findMemoryType(stagingReq.memoryTypeBits,
                                              vk::MemoryPropertyFlagBits::eHostVisible |
                                                  vk::MemoryPropertyFlagBits::eHostCoherent)};
        vk::raii::DeviceMemory stagingMemory{device, stagingMai};
        stagingBuffer.bindMemory(*stagingMemory, 0);

        void *data = stagingMemory.mapMemory(0, imageSize);
        memcpy(data, img.data(), (size_t)imageSize);
        stagingMemory.unmapMemory();

        vk::ImageCreateInfo imageCi{
            .imageType = vk::ImageType::e2D,
            .format = vk::Format::eR8G8B8A8Unorm,
            .extent = {(uint32_t)img.width, (uint32_t)img.height, 1},
            .mipLevels = 1,
            .arrayLayers = 1,
            .samples = vk::SampleCountFlagBits::e1,
            .tiling = vk::ImageTiling::eOptimal,
            .usage = vk::ImageUsageFlagBits::eTransferDst |
                     vk::ImageUsageFlagBits::eSampled,
            .sharingMode = vk::SharingMode::eExclusive,
            .initialLayout = vk::ImageLayout::eUndefined};

        textureImage = vk::raii::Image{device, imageCi};

        auto imageReq = textureImage.getMemoryRequirements();
        vk::MemoryAllocateInfo imageMai{
            .allocationSize = imageReq.size,
            .memoryTypeIndex = findMemoryType(imageReq.memoryTypeBits,
                                              vk::MemoryPropertyFlagBits::eDeviceLocal)};
        textureImageMemory = vk::raii::DeviceMemory{device, imageMai};
        textureImage.bindMemory(*textureImageMemory, 0);

        transitionImageLayout(*textureImage,
                              vk::ImageLayout::eUndefined,
                              vk::ImageLayout::eTransferDstOptimal);

        auto cmd = beginSingleTimeCommands();

        vk::BufferImageCopy region{
            .bufferOffset = 0,
            .bufferRowLength = 0,
            .bufferImageHeight = 0,
            .imageSubresource = {vk::ImageAspectFlagBits::eColor, 0, 0, 1},
            .imageOffset = {0, 0, 0},
            .imageExtent = {(uint32_t)img.width, (uint32_t)img.height, 1}};

        cmd.copyBufferToImage(*stagingBuffer, *textureImage,
                              vk::ImageLayout::eTransferDstOptimal, region);

        endSingleTimeCommands(cmd);

        transitionImageLayout(*textureImage,
                              vk::ImageLayout::eTransferDstOptimal,
                              vk::ImageLayout::eShaderReadOnlyOptimal);
    }

    void createTextureImageView()
    {
        vk::ImageViewCreateInfo ci{
            .image = *textureImage,
            .viewType = vk::ImageViewType::e2D,
            .format = vk::Format::eR8G8B8A8Unorm,
            .subresourceRange = {vk::ImageAspectFlagBits::eColor, 0, 1, 0, 1}};

        textureImageView = vk::raii::ImageView{device, ci};
    }

    void createTextureSampler()
    {
        vk::SamplerCreateInfo ci{
            .magFilter = vk::Filter::eLinear,
            .minFilter = vk::Filter::eLinear,
            .mipmapMode = vk::SamplerMipmapMode::eLinear,
            .addressModeU = vk::SamplerAddressMode::eRepeat,
            .addressModeV = vk::SamplerAddressMode::eRepeat,
            .addressModeW = vk::SamplerAddressMode::eRepeat,
            .mipLodBias = 0.0f,
            .anisotropyEnable = vk::False,
            .maxAnisotropy = 1.0f,
            .compareEnable = vk::False,
            .compareOp = vk::CompareOp::eAlways,
            .minLod = 0.0f,
            .maxLod = 0.0f,
            .borderColor = vk::BorderColor::eIntOpaqueBlack,
            .unnormalizedCoordinates = vk::False};

        textureSampler = vk::raii::Sampler{device, ci};
    }

    void createDescriptorPool()
    {
        std::array<vk::DescriptorPoolSize, 3> sizes = {{{.type = vk::DescriptorType::eUniformBuffer,
                                                         .descriptorCount = 2 * MAX_FRAMES_IN_FLIGHT},
                                                        {.type = vk::DescriptorType::eSampledImage,
                                                         .descriptorCount = 1},
                                                        {.type = vk::DescriptorType::eSampler,
                                                         .descriptorCount = 1}}};

        vk::DescriptorPoolCreateInfo ci{
            .flags = vk::DescriptorPoolCreateFlagBits::eFreeDescriptorSet,
            .maxSets = 2 * MAX_FRAMES_IN_FLIGHT + 1,
            .poolSizeCount = (uint32_t)sizes.size(),
            .pPoolSizes = sizes.data()};

        descriptorPool = vk::raii::DescriptorPool{device, ci};
    }

    void createSceneDescriptorSets()
    {
        std::vector<vk::DescriptorSetLayout> layouts(MAX_FRAMES_IN_FLIGHT, *sceneSetLayout);

        vk::DescriptorSetAllocateInfo ai{
            .descriptorPool = *descriptorPool,
            .descriptorSetCount = MAX_FRAMES_IN_FLIGHT,
            .pSetLayouts = layouts.data()};

        sceneDescriptorSets = device.allocateDescriptorSets(ai);

        for (int i = 0; i < MAX_FRAMES_IN_FLIGHT; ++i)
        {
            vk::DescriptorBufferInfo bi{
                .buffer = *sceneUboBuffers[i],
                .offset = 0,
                .range = sizeof(SceneUBO)};

            vk::WriteDescriptorSet w{
                .dstSet = *sceneDescriptorSets[i],
                .dstBinding = 0,
                .descriptorCount = 1,
                .descriptorType = vk::DescriptorType::eUniformBuffer,
                .pBufferInfo = &bi};

            device.updateDescriptorSets(w, {});
        }
    }

    void createObjectDescriptorSets(Drawable &d)
    {
        std::vector<vk::DescriptorSetLayout> layouts(MAX_FRAMES_IN_FLIGHT, *objectSetLayout);
        vk::DescriptorSetAllocateInfo ai{
            .descriptorPool = *descriptorPool,
            .descriptorSetCount = MAX_FRAMES_IN_FLIGHT,
            .pSetLayouts = layouts.data()};

        d.descriptorSets = device.allocateDescriptorSets(ai);

        for (int i = 0; i < MAX_FRAMES_IN_FLIGHT; ++i)
        {
            vk::DescriptorBufferInfo bi{
                .buffer = *d.objectUboBuffers[i],
                .offset = 0,
                .range = sizeof(ObjectUBO)};

            vk::WriteDescriptorSet w{
                .dstSet = *d.descriptorSets[i],
                .dstBinding = 0,
                .descriptorCount = 1,
                .descriptorType = vk::DescriptorType::eUniformBuffer,
                .pBufferInfo = &bi};

            device.updateDescriptorSets(w, {});
        }
    }

    void createTextureDescriptorSet()
    {
        vk::DescriptorSetAllocateInfo ai{
            .descriptorPool = *descriptorPool,
            .descriptorSetCount = 1,
            .pSetLayouts = &*textureSetLayout};

        auto sets = device.allocateDescriptorSets(ai);
        textureDescriptorSet = std::move(sets[0]);

        vk::DescriptorImageInfo imageInfo{
            .imageView = *textureImageView,
            .imageLayout = vk::ImageLayout::eShaderReadOnlyOptimal};

        vk::DescriptorImageInfo samplerInfo{
            .sampler = *textureSampler};

        std::array<vk::WriteDescriptorSet, 2> writes = {{{.dstSet = *textureDescriptorSet,
                                                          .dstBinding = 0,
                                                          .descriptorCount = 1,
                                                          .descriptorType = vk::DescriptorType::eSampledImage,
                                                          .pImageInfo = &imageInfo},
                                                         {.dstSet = *textureDescriptorSet,
                                                          .dstBinding = 1,
                                                          .descriptorCount = 1,
                                                          .descriptorType = vk::DescriptorType::eSampler,
                                                          .pImageInfo = &samplerInfo}}};

        device.updateDescriptorSets(writes, {});
    }

    void createCommandBuffers()
    {
        vk::CommandBufferAllocateInfo ai{
            .commandPool = *commandPool,
            .level = vk::CommandBufferLevel::ePrimary,
            .commandBufferCount = MAX_FRAMES_IN_FLIGHT};

        commandBuffers = vk::raii::CommandBuffers{device, ai};
    }

    void createSyncObjects()
    {
        imageAvailableSemaphores.reserve(MAX_FRAMES_IN_FLIGHT);
        renderFinishedSemaphores.reserve(swapChainImages.size());
        inFlightFences.reserve(MAX_FRAMES_IN_FLIGHT);

        for (int i = 0; i < MAX_FRAMES_IN_FLIGHT; ++i)
        {
            imageAvailableSemaphores.emplace_back(device, vk::SemaphoreCreateInfo{});
            inFlightFences.emplace_back(device, vk::FenceCreateInfo{.flags = vk::FenceCreateFlagBits::eSignaled});
        }
        for (size_t i = 0; i < swapChainImages.size(); ++i)
        {
            renderFinishedSemaphores.emplace_back(device, vk::SemaphoreCreateInfo{});
        }
    }

    void updateUniformBuffer(uint32_t frame)
    {
        static auto startTime = std::chrono::high_resolution_clock::now();
        auto now = std::chrono::high_resolution_clock::now();
        double time = std::chrono::duration<double>(now - startTime).count();

        Matrix4 view = Matrix4::lookAt(
            Vector3{0.0, 0.0, 3.0},
            Vector3{0.0, 0.0, 0.0},
            Vector3{0.0, 1.0, 0.0});

        Matrix4 proj = Matrix4::perspective(
            Math::radians(45.0),
            swapChainExtent.width / (double)swapChainExtent.height,
            0.1, 20.0);

        SceneUBO scene{};
        mat4ToFloat(view, scene.view);
        mat4ToFloat(proj, scene.proj);
        memcpy(sceneUboMapped[frame], &scene, sizeof(scene));

        double angle = std::fmod(time * 0.7, 2.0 * Math::PI);
        Transform t{Vector3::zero(),
                    Quaternion::fromAxisAngle(Vector3{0.0, 1.0, 0.0}, angle),
                    Vector3::one()};

        ObjectUBO obj;
        mat4ToFloat(t.toMatrix4(), obj.model);
        memcpy(sphere->objectUboMapped[frame], &obj, sizeof(obj));

    }

    void recordCommandBuffer(vk::raii::CommandBuffer &cmd, uint32_t imageIndex)
    {
        cmd.begin({});

        std::array<vk::ClearValue, 2> clears{};
        clears[0].color = vk::ClearColorValue{0.05f, 0.05f, 0.1f, 1.0f};
        clears[1].depthStencil = vk::ClearDepthStencilValue{1.0f, 0};

        vk::RenderPassBeginInfo rp{
            .renderPass = *renderPass,
            .framebuffer = *swapChainFramebuffers[imageIndex],
            .renderArea = {{0, 0}, swapChainExtent},
            .clearValueCount = (uint32_t)clears.size(),
            .pClearValues = clears.data()};

        cmd.beginRenderPass(rp, vk::SubpassContents::eInline);
        cmd.bindPipeline(vk::PipelineBindPoint::eGraphics, *graphicsPipeline);

        vk::Viewport viewport{
            0.0f, 0.0f,
            (float)swapChainExtent.width, (float)swapChainExtent.height,
            0.0f, 1.0f};
        cmd.setViewport(0, viewport);

        vk::Rect2D scissor{{0, 0}, swapChainExtent};
        cmd.setScissor(0, scissor);

        cmd.bindDescriptorSets(vk::PipelineBindPoint::eGraphics, *pipelineLayout,
                               0, *sceneDescriptorSets[currentFrame], {});
        cmd.bindDescriptorSets(vk::PipelineBindPoint::eGraphics, *pipelineLayout,
                               1, *sphere->descriptorSets[currentFrame], {});
        cmd.bindDescriptorSets(vk::PipelineBindPoint::eGraphics, *pipelineLayout,
                               2, *textureDescriptorSet, {});

        cmd.bindVertexBuffers(0, *sphere->vertexBuffer, {0});
        cmd.bindIndexBuffer(*sphere->indexBuffer, 0, vk::IndexType::eUint32);
        cmd.drawIndexed(sphere->indexCount, 1, 0, 0, 0);

        cmd.endRenderPass();
        cmd.end();
    }

    void drawFrame()
    {
        auto fenceResult = device.waitForFences(*inFlightFences[currentFrame], vk::True, UINT64_MAX);
        (void)fenceResult;

        auto [acquireResult, imageIndex] = swapChain.acquireNextImage(
            UINT64_MAX, *imageAvailableSemaphores[currentFrame], nullptr);

        if (acquireResult != vk::Result::eSuccess && acquireResult != vk::Result::eSuboptimalKHR)
            throw std::runtime_error("acquireNextImage falhou");

        device.resetFences(*inFlightFences[currentFrame]);
        commandBuffers[currentFrame].reset();

        updateUniformBuffer(currentFrame);
        recordCommandBuffer(commandBuffers[currentFrame], imageIndex);

        vk::Semaphore waitSem = *imageAvailableSemaphores[currentFrame];
        vk::Semaphore signalSem = *renderFinishedSemaphores[imageIndex];

        vk::PipelineStageFlags waitStage = vk::PipelineStageFlagBits::eColorAttachmentOutput;

        vk::SubmitInfo si{
            .waitSemaphoreCount = 1,
            .pWaitSemaphores = &waitSem,
            .pWaitDstStageMask = &waitStage,
            .commandBufferCount = 1,
            .pCommandBuffers = &*commandBuffers[currentFrame],
            .signalSemaphoreCount = 1,
            .pSignalSemaphores = &signalSem};

        graphicsQueue.submit(si, *inFlightFences[currentFrame]);

        vk::PresentInfoKHR pi{
            .waitSemaphoreCount = 1,
            .pWaitSemaphores = &signalSem,
            .swapchainCount = 1,
            .pSwapchains = &*swapChain,
            .pImageIndices = &imageIndex};

        auto presentResult = presentQueue.presentKHR(pi);
        (void)presentResult;

        currentFrame = (currentFrame + 1) % MAX_FRAMES_IN_FLIGHT;
    }

    void mainLoop()
    {
        while (!glfwWindowShouldClose(window))
        {
            glfwPollEvents();
            drawFrame();
        }
    }
};

int main()
{
    VulkanApp app;
    try
    {
        app.run();
    }
    catch (const std::exception &e)
    {
        std::fprintf(stderr, "Erro: %s\n", e.what());
        return 1;
    }
    return 0;
}