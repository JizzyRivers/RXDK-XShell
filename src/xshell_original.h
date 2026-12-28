// The link between this source and the parts of XShell that are still the
// console's code. tools/delink.py reads these two macros out of src/.
#pragma once

// This definition takes the place of the original function at `address`
// (8 hex digits). Every call and table entry is redirected to it.
#define XS_REPLACE(address) __asm__("_xs_new_" #address)

// A function or data item still in the original code or data.
#define XS_ORIGINAL(address) __asm__("_xs_at_" #address)

#define XS_THISCALL __attribute__((thiscall))
#define XS_STDCALL __attribute__((stdcall))
