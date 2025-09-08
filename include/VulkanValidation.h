#ifndef VULKAN_VALIDATION_HTRQ
#define VULKAN_VALIDATION_HTRQ
#define GLFW_INCLUDE_VULKAN
#include <vector>
#include <GLFW/glfw3.h>
#include <iostream>

const bool validationEnabled = true;

const std::vector<const char*> validationLayers = {
    "VK_LAYER_KHRONOS_validation"
};

static VKAPI_ATTR VkBool32 VKAPI_CALL debugCallback(
    VkDebugReportFlagsEXT flags,
    VkDebugReportObjectTypeEXT objType,
    uint64_t obj,
    size_t location,
    int32_t code,
    const char * layerPrefix,
    const char * message,
    void * userData
)
{
    if (flags & VK_DEBUG_REPORT_ERROR_BIT_EXT)
    {
        std::cout << "VALIDATION ERROR: " << message << '\n';
        return VK_FALSE;
    }

    if (flags & VK_DEBUG_REPORT_WARNING_BIT_EXT)
    {
        std::cout << "VALIDATION WARNING: " << message << '\n';
        return VK_TRUE;
    }

    return VK_FALSE;
}

static VkResult createDebugReportCallbackEXT(
    VkInstance instance,
    const VkDebugReportCallbackCreateInfoEXT* pCreateInfo,
    const VkAllocationCallbacks* pAllocator,
    VkDebugReportCallbackEXT* pCallback
)
{
    auto func = (PFN_vkCreateDebugReportCallbackEXT)vkGetInstanceProcAddr(instance, "vkCreateDebugReportCallbackEXT");

    if (func != nullptr)
    {
        return func(instance, pCreateInfo, pAllocator, pCallback);
    }
    else
    {
        
        return VK_ERROR_EXTENSION_NOT_PRESENT;
    }
}

static void destroyDebugReportCallbackEXT(
    VkInstance instance, 
    VkDebugReportCallbackEXT callback,
    const VkAllocationCallbacks* pAllocator
)
{
    auto func = (PFN_vkDestroyDebugReportCallbackEXT)vkGetInstanceProcAddr(instance, "vkDestroyDebugReportCallbackEXT");

    if (func != nullptr)
    {
        func(instance, callback, pAllocator);
    }
}

#endif