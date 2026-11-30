#define VULKAN_HPP_NO_STRUCT_CONSTRUCTORS
#include <vulkan/vulkan_raii.hpp>
#include <glfw3.h>
#include "../../logger/logger.hpp"
#include <stdexcept>
#include <cstdlib>
#include <memory>
#include <algorithm>
#include <stdexcept>

namespace heartCore { namespace graphics {
namespace API {

	struct VulkanContext {

		std::unique_ptr<vk::raii::PhysicalDevice> physicalDevice;

		std::vector<const char*> requiredDeviceExtension = { vk::KHRSwapchainExtensionName };
	
		std::unique_ptr<vk::raii::Instance> instance;
		std::unique_ptr<vk::raii::Context> context;
		std::unique_ptr<vk::raii::Device> device;

		std::unique_ptr<vk::raii::Queue> graphicsQueue;

		void cleanup();

		bool initVulkan();
		// on failure throw exception
		void initInstance();
		bool isDeviceSuitable(vk::raii::PhysicalDevice const& physicalDevice);
		void pickPhysicalDevice();
		void createLogicalDevice();

	
	private:
		const std::vector<char const*> validationLayers = { "VK_LAYER_KHRONOS_validation" };
#ifdef NDEBUG
		static constexpr bool enableValidationLayers = false;
#else
		static constexpr bool enableValidationLayers = true;
#endif
	};

} } }