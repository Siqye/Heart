#define VULKAN_HPP_NO_STRUCT_CONSTRUCTORS
#define VK_USE_PLATFORM_WIN32_KHR
#define GLFW_INCLUDE_VULKAN

#include <vulkan/vulkan_raii.hpp>
#include <glfw3.h>
#include "../../logger/logger.hpp"
#include <stdexcept>
#include <cstdlib>
#include <memory>
#include <algorithm>

namespace heartCore { namespace graphics {
namespace API {

	struct VulkanContext {

		std::unique_ptr<vk::raii::PhysicalDevice> physicalDevice;

		std::vector<const char*> requiredDeviceExtension = { vk::KHRSwapchainExtensionName };
	
		std::unique_ptr<vk::raii::Instance> instance;
		std::unique_ptr<vk::raii::Context> context;
		std::unique_ptr<vk::raii::Device> device;

		std::unique_ptr<vk::raii::Queue> graphicsQueue;

		std::unique_ptr<vk::raii::SurfaceKHR> surface;

		// catches exception from init methods
		bool initVulkan(GLFWwindow* window);

		void cleanup();

		// on failure throw exception
		void initInstance();
		bool isDeviceSuitable(vk::raii::PhysicalDevice const& physicalDevice);
		void pickPhysicalDevice();
		void createLogicalDevice();
		void createSurface(GLFWwindow* window);
	
	private:
		const std::vector<char const*> validationLayers = { "VK_LAYER_KHRONOS_validation" };
#ifdef NDEBUG
		static constexpr bool enableValidationLayers = false;
#else
		static constexpr bool enableValidationLayers = true;
#endif
	};

} } }