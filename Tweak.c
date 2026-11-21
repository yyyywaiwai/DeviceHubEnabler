#include <dlfcn.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <substrate.h>
#include <sys/sysctl.h>

// Let the DDI's own initializer construct its resilient Swift value.
// shortcut: private Swift symbols may change with a DDI update; revisit if a required symbol disappears.
#define DEVICEHUB_PRIMARY_VIDEO 0x04
#define DEVICEHUB_SYSTEM_AUDIO 0x08
#define DEVICEHUB_DISPLAY_INFO 0x80
#define DEVICEHUB_STREAM_FEATURES (DEVICEHUB_PRIMARY_VIDEO | DEVICEHUB_SYSTEM_AUDIO | DEVICEHUB_DISPLAY_INFO)
_Static_assert(DEVICEHUB_STREAM_FEATURES == 0x8c,
               "Primary video, system audio, and display info must be enabled");

typedef void __attribute__((swiftcall)) (*FeatureInit)(void * __attribute__((swift_indirect_result)), uint64_t);
static FeatureInit initFeatures;

static void __attribute__((swiftcall)) currentFeatures(void * __attribute__((swift_indirect_result)) result) {
    initFeatures(result, DEVICEHUB_STREAM_FEATURES);
}

static bool __attribute__((swiftcall)) isCustomerRestricted(void) {
    return false;
}

__attribute__((constructor)) static void installHooks(void) {
    char version[32];
    size_t length = sizeof(version);
    if (sysctlbyname("kern.osproductversion", version, &length, NULL, 0) != 0 ||
        length == 0 || version[length - 1] != '\0') return;
    char *end;
    long major = strtol(version, &end, 10);
    if (major < 17 || major >= 27 || (end == version) || (*end != '.' && *end != '\0')) return;

    void *features = dlsym(RTLD_DEFAULT, "$s19CoreDeviceUtilities28MediaStreamSupportedFeaturesV7currentACvgZ");
    initFeatures = (FeatureInit)dlsym(RTLD_DEFAULT, "$s19CoreDeviceUtilities28MediaStreamSupportedFeaturesV8rawValueACs6UInt64V_tcfC");
    void *restricted = dlsym(RTLD_DEFAULT, "$s19CoreDeviceUtilities07CurrentB0V20isCustomerRestrictedSbvg");
    if (!features || !initFeatures || !restricted) return;

    MSHookFunction(features, (void *)currentFeatures, NULL);
    MSHookFunction(restricted, (void *)isCustomerRestricted, NULL);
}
