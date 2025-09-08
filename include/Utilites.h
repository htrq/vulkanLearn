#ifndef UTILITES_HTRQ
#define UTILITES_HTRQ
#include <fstream>

const std::vector<const char *> deviceExtensions = { VK_KHR_SWAPCHAIN_EXTENSION_NAME };

struct QueueFamilyIndices
{
    int graphicsFamily { -1 };  // location of Graphics Queue Family
    int presentationFamily { -1 };

    // check if queue families are correct
    bool isValid()
    {
        return graphicsFamily >= 0 && presentationFamily >= 0;
    }
};

struct SwapChainDetails {
    VkSurfaceCapabilitiesKHR surfaceCapabilities;   // surface properties images, size/extent
    std::vector<VkSurfaceFormatKHR> formats;        // surface image formats RGBA and size
    std::vector<VkPresentModeKHR> presentationModes; // how images should be presented to screen
};

struct SwapchainImage {
    VkImage image;
    VkImageView imageView;
};

static std::vector<char> readFile(const std::string &filename)
{
    std::ifstream file(filename, std::ios::in | std::ios::binary | std::ios::ate);

    // check if file streamsuccessfully opened
    if(!file.is_open())
    {
        throw std::runtime_error("failed to open a file!");
    }

    //tell the current position in the end of the file and its used to resize file buffer
    size_t fileSize = (size_t)file.tellg();
    std::vector<char> fileBuffer(fileSize);

    // go to position 0 of the file
    file.seekg(0);

    // read the file data into the buffer (stram "fileSize" in total)
    file.read(fileBuffer.data(), fileSize);

    file.close();

    return fileBuffer;
}

#endif