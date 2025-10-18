#include "gpu.h"

/* ============================================================ */
/* ================== Vulkan Instance Builder ================= */
/* ============================================================ */

VulkanInstanceBuilder::VulkanInstanceBuilder() {
    // Create the app
    appinfo.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
    appinfo.pNext = nullptr;
    appinfo.pApplicationName = "DEFAULT VULKAN NAME";
    appinfo.applicationVersion = VK_MAKE_API_VERSION(0, 1, 0, 0);
    appinfo.pEngineName = "DEFAULT ENGINE NAME";
    appinfo.engineVersion = VK_MAKE_API_VERSION(0, 1, 0, 0);
    appinfo.apiVersion = VK_API_VERSION_1_3;

    // Get Required Extensions
    uint32_t reqExtCount;
    auto reqExt = SDL_Vulkan_GetInstanceExtensions(&reqExtCount);

    for (uint32_t i = 0; i < reqExtCount; i++) {
        extensions.push_back(reqExt[i]);
    }

    // Create Instance
    instanceinfo.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
    instanceinfo.pNext = nullptr;
    instanceinfo.flags = 0;
    instanceinfo.pApplicationInfo = &appinfo;
    instanceinfo.enabledLayerCount = 0;
    instanceinfo.ppEnabledLayerNames = nullptr;
    instanceinfo.enabledExtensionCount = reqExtCount;
    instanceinfo.ppEnabledExtensionNames = extensions.data();
}
// Defaults to "DEFAULT VULKAN NAME"
VulkanInstanceBuilder& VulkanInstanceBuilder::ApplicationName(const char* name) {
    appinfo.pApplicationName = name;
    return *this;
}
// Defaults to 1.0.0
VulkanInstanceBuilder& VulkanInstanceBuilder::ApplicationVersion(uint32_t version) {
    appinfo.applicationVersion = version;
    return *this;
}
// Defaults to "DEFAULT ENGINE NAME"
VulkanInstanceBuilder& VulkanInstanceBuilder::EngineName(const char* name) {
    appinfo.pEngineName = name;
    return *this;
}
// Defaults to 1.0.0
VulkanInstanceBuilder& VulkanInstanceBuilder::EngineVersion(uint32_t version) {
    appinfo.engineVersion = version;
    return *this;
}
// Defaults to 1.3
VulkanInstanceBuilder& VulkanInstanceBuilder::API(uint32_t version) {
    appinfo.apiVersion = version;
    return *this;
}
VulkanInstanceBuilder& VulkanInstanceBuilder::AddLayer(const char* layer) {
    layers.push_back(layer);
    return *this;
}
VulkanInstanceBuilder& VulkanInstanceBuilder::AddExtension(const char* extension) {
    extensions.push_back(extension);
    return *this;
}

Instance VulkanInstanceBuilder::Create() {
    instanceinfo.enabledLayerCount = layers.size();
    instanceinfo.ppEnabledLayerNames = layers.data();
    instanceinfo.enabledExtensionCount = extensions.size();
    instanceinfo.ppEnabledExtensionNames = extensions.data();

    VkInstance instance;
    if (!vkCreateInstance(&instanceinfo, nullptr, &instance)) {
        std::cout << "[ERROR]: Could not initialize vulkan instance!" << std::endl;
    }

    return Instance(instance);
}