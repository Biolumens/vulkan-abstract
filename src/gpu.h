#pragma once
#include <iostream>
#include <vector>
#include <string>

#include "vulkan/vulkan.h"
#include "SDL3/SDL.h"
#include "SDL3/SDL_vulkan.h"

class GPU {
    private:
    VkInstance m_Instance;
};

struct Instance {
    VkInstance ptr;
    VkApplicationInfo app;

    operator VkInstance() { return ptr; }

    Instance(VkInstance inst)
    : ptr(inst) {}
};

struct VulkanInstanceBuilder {

    std::vector<const char*> layers;
    std::vector<const char*> extensions;
    VkApplicationInfo appinfo;
    VkInstanceCreateInfo instanceinfo;

    VulkanInstanceBuilder();
    // Defaults to "DEFAULT VULKAN NAME"
    VulkanInstanceBuilder& ApplicationName(const char* name);
    // Defaults to 1.0.0
    VulkanInstanceBuilder& ApplicationVersion(uint32_t version);
    // Defaults to "DEFAULT ENGINE NAME"
    VulkanInstanceBuilder& EngineName(const char* name);
    // Defaults to 1.0.0
    VulkanInstanceBuilder& EngineVersion(uint32_t version);
    // Defaults to 1.3
    VulkanInstanceBuilder& API(uint32_t version);
    VulkanInstanceBuilder& AddLayer(const char* layer);
    VulkanInstanceBuilder& AddExtension(const char* extension);

    Instance Create();
};