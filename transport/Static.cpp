/*
 * Copyright (C) 2016 The Android Open Source Project
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *      http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

// All static variables go here, to control initialization and
// destruction order in the library.

#include <hidl/Static.h>
#include "InternalStatic.h"

#include <android/hidl/manager/1.0/IServiceManager.h>
#include <dlfcn.h>
#include <utils/Mutex.h>

namespace android {
namespace hardware {
namespace details {

DoNotDestruct<ConcurrentMap<const ::android::hidl::base::V1_0::IBase*,
                            wp<::android::hardware::BHwBinder>>>
        gBnMap{};

// TODO(b/122472540): replace with single, hidden map
DoNotDestruct<ConcurrentMap<wp<::android::hidl::base::V1_0::IBase>, SchedPrio>> gServicePrioMap{};
DoNotDestruct<ConcurrentMap<wp<::android::hidl::base::V1_0::IBase>, bool>> gServiceSidMap{};

BnConstructorMap& getBnConstructorMap() {
    static BnConstructorMap& map = *new BnConstructorMap();
    return map;
}

BsConstructorMap& getBsConstructorMap() {
    static BsConstructorMap& map = *new BsConstructorMap();
    return map;
}

template <typename Map>
static Map* getLegacyMap(const char* symbol) {
    // Not cached: the shim may be dlopen()ed after the first lookup.
    void* handle = dlopen("libhidlbase_shim.so", RTLD_NOW | RTLD_NOLOAD);
    if (handle == nullptr) return nullptr;
    auto* map = static_cast<DoNotDestruct<Map>*>(dlsym(handle, symbol));
    dlclose(handle);
    return map == nullptr ? nullptr : &map->get();
}

BnConstructorMap* getLegacyBnConstructorMap() {
    return getLegacyMap<BnConstructorMap>("_ZN7android8hardware7details17gBnConstructorMapE");
}

BsConstructorMap* getLegacyBsConstructorMap() {
    return getLegacyMap<BsConstructorMap>("_ZN7android8hardware7details17gBsConstructorMapE");
}

}  // namespace details
}  // namespace hardware
}  // namespace android
