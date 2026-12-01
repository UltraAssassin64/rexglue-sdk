/**
 * @file        base/mach_vm_compat.h
 * @brief       mach_vm_region on every Apple target
 *
 * @license     BSD 3-Clause License
 *              See LICENSE file in the project root for full license text.
 *
 * @remarks     The iOS SDK refuses <mach/mach_vm.h> ("mach_vm.h unsupported"). On 64-bit iOS the
 *              vm_region_64 call of <mach/vm_map.h> takes the same arguments with vm_address_t and
 *              vm_size_t, which are 64 bits there, so this forwards to it.
 */

#pragma once

#include <rex/platform.h>

#if REX_PLATFORM_MAC

#include <mach/mach.h>
#include <mach/vm_region.h>

#if REX_PLATFORM_IOS

#include <mach/vm_map.h>

static_assert(sizeof(vm_address_t) == sizeof(mach_vm_address_t) &&
              sizeof(vm_size_t) == sizeof(mach_vm_size_t),
              "vm_region_64 stands in for mach_vm_region only on 64-bit targets");

namespace rex::detail {

inline kern_return_t mach_vm_region(vm_map_read_t task, mach_vm_address_t* address,
                                    mach_vm_size_t* size, vm_region_flavor_t flavor,
                                    vm_region_info_t info, mach_msg_type_number_t* info_count,
                                    mach_port_t* object_name) {
  vm_address_t vm_address = static_cast<vm_address_t>(*address);
  vm_size_t vm_size = 0;
  const kern_return_t kr =
      ::vm_region_64(task, &vm_address, &vm_size, flavor, info, info_count, object_name);
  *address = static_cast<mach_vm_address_t>(vm_address);
  *size = static_cast<mach_vm_size_t>(vm_size);
  return kr;
}

}  // namespace rex::detail

using rex::detail::mach_vm_region;

#else  // macOS

#include <mach/mach_vm.h>

#endif  // REX_PLATFORM_IOS

#endif  // REX_PLATFORM_MAC
