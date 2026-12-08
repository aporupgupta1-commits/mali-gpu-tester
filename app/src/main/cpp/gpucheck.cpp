#include <jni.h>
#include <vulkan/vulkan.h>
#include <sstream>
#include <string>
#include <vector>

static std::string versionString(uint32_t v) {
    std::ostringstream out;
    out << VK_VERSION_MAJOR(v) << "."
        << VK_VERSION_MINOR(v) << "."
        << VK_VERSION_PATCH(v);
    return out.str();
}

extern "C"
JNIEXPORT jstring JNICALL
Java_com_example_maligputester_NativeVulkan_getGpuInfo(
        JNIEnv* env, jobject /* thiz */) {

    std::ostringstream out;
    uint32_t instanceVersion = VK_API_VERSION_1_0;

    auto enumVersion = reinterpret_cast<PFN_vkEnumerateInstanceVersion>(
        vkGetInstanceProcAddr(VK_NULL_HANDLE, "vkEnumerateInstanceVersion"));

    if (enumVersion != nullptr) {
        VkResult vr = enumVersion(&instanceVersion);
        if (vr != VK_SUCCESS) {
            out << "Vulkan version query failed: " << vr;
            return env->NewStringUTF(out.str().c_str());
        }
    }

    out << "Vulkan loader version: " << versionString(instanceVersion) << "\n\n";

    VkApplicationInfo appInfo{};
    appInfo.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
    appInfo.pApplicationName = "Mali GPU Tester";
    appInfo.applicationVersion = 1;
    appInfo.pEngineName = "None";
    appInfo.engineVersion = 1;
    appInfo.apiVersion = VK_API_VERSION_1_0;

    VkInstanceCreateInfo createInfo{};
    createInfo.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
    createInfo.pApplicationInfo = &appInfo;

    VkInstance instance = VK_NULL_HANDLE;
    VkResult result = vkCreateInstance(&createInfo, nullptr, &instance);

    if (result != VK_SUCCESS) {
        out << "vkCreateInstance FAILED\nResult code: " << result
            << "\n\nAndroid Vulkan Loader বা driver চালু করতে পারেনি।";
        return env->NewStringUTF(out.str().c_str());
    }

    uint32_t count = 0;
    result = vkEnumeratePhysicalDevices(instance, &count, nullptr);

    if (result != VK_SUCCESS || count == 0) {
        out << "Vulkan instance তৈরি হয়েছে, কিন্তু কোনো physical GPU পাওয়া যায়নি."
            << "\nResult: " << result << ", device count: " << count;
        vkDestroyInstance(instance, nullptr);
        return env->NewStringUTF(out.str().c_str());
    }

    std::vector<VkPhysicalDevice> devices(count);
    result = vkEnumeratePhysicalDevices(instance, &count, devices.data());

    if (result != VK_SUCCESS) {
        out << "GPU list read failed. Result: " << result;
        vkDestroyInstance(instance, nullptr);
        return env->NewStringUTF(out.str().c_str());
    }

    out << "Detected Vulkan device count: " << count << "\n\n";

    for (uint32_t i = 0; i < count; ++i) {
        VkPhysicalDeviceProperties props{};
        vkGetPhysicalDeviceProperties(devices[i], &props);

        out << "GPU " << (i + 1) << "\n";
        out << "Name: " << props.deviceName << "\n";
        out << "Device type: ";

        switch (props.deviceType) {
            case VK_PHYSICAL_DEVICE_TYPE_INTEGRATED_GPU:
                out << "Integrated GPU";
                break;
            case VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU:
                out << "Discrete GPU";
                break;
            case VK_PHYSICAL_DEVICE_TYPE_VIRTUAL_GPU:
                out << "Virtual GPU";
                break;
            case VK_PHYSICAL_DEVICE_TYPE_CPU:
                out << "CPU renderer (not the Mali hardware GPU)";
                break;
            default:
                out << "Other / unknown";
                break;
        }

        out << "\nDevice API version: " << versionString(props.apiVersion);
        out << "\nDriver version: " << props.driverVersion;
        out << "\nVendor ID: 0x" << std::hex << props.vendorID;
        out << "\nDevice ID: 0x" << props.deviceID << std::dec << "\n\n";
    }

    out << "পরীক্ষা সম্পন্ন। GPU নাম ও Device type দেখে ফলাফল বুঝুন।";
    vkDestroyInstance(instance, nullptr);
    return env->NewStringUTF(out.str().c_str());
}
