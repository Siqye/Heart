#define VULKAN_HPP_NO_STRUCT_CONSTRUCTORS
#define VK_USE_PLATFORM_WIN32_KHR
#define GLFW_INCLUDE_VULKAN

#include <vulkan/vulkan_raii.hpp>
#include <glfw3.h>
#include "../../logger/logger.hpp"
#include <stdexcept>
#include <cstdlib>
#include <memory>
#include <assert.h>
#include <cstring>
#include <algorithm>
#include <limits>

namespace heartCore { namespace graphics {
namespace API {

	struct VulkanContext {

		std::unique_ptr<vk::raii::PhysicalDevice> physicalDevice;

		std::vector<const char*> requiredDeviceExtension = { vk::KHRSwapchainExtensionName };
	
		std::unique_ptr<vk::raii::Instance> instance;
		std::unique_ptr<vk::raii::Context> context;
		std::unique_ptr<vk::raii::Device> device;

		std::unique_ptr<vk::raii::Queue> graphicsQueue;

		const std::vector<char const*> validationLayers = { "VK_LAYER_KHRONOS_validation" };
		std::unique_ptr<vk::raii::SurfaceKHR> surface;

		std::unique_ptr<vk::raii::SwapchainKHR> swapChain;
		std::vector<vk::Image>           swapChainImages;
		vk::SurfaceFormatKHR             swapChainSurfaceFormat;
		vk::Extent2D                     swapChainExtent;
		std::vector<vk::raii::ImageView> swapChainImageViews;

		// catches exception from init methods
		bool initVulkan(GLFWwindow* window);

		void cleanup();

		// on fail throw exception
		void initInstance();
		bool isDeviceSuitable(vk::raii::PhysicalDevice const& physicalDevice);
		void pickPhysicalDevice();
		void createLogicalDevice();
		void createSurface(GLFWwindow* window);
		void createSwapChain(GLFWwindow* window);

		static uint32_t chooseSwapMinImageCount(vk::SurfaceCapabilitiesKHR const& surfaceCapabilities);

		static vk::SurfaceFormatKHR chooseSwapSurfaceFormat(std::vector<vk::SurfaceFormatKHR> const& availableFormats);

		static vk::PresentModeKHR chooseSwapPresentMode(std::vector<vk::PresentModeKHR> const& availablePresentModes);

		vk::Extent2D chooseSwapExtent(vk::SurfaceCapabilitiesKHR const& capabilities, GLFWwindow* window);

		std::vector<const char*> getRequiredInstanceExtensions();
	
	private:
#ifdef NDEBUG
		static constexpr bool enableValidationLayers = false;
#else
		static constexpr bool enableValidationLayers = true;
#endif
	};

} } }