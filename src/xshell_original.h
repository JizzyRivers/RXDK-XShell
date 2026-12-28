// The link between this source and the parts of XShell that are still the
// console's code. tools/delink.py reads these two macros out of src/.
#pragma once

// This definition takes the place of the original function at `address`
// (8 hex digits). Every call and table entry is redirected to it.
#define XS_REPLACE(address) __asm__("_xs_new_" #address)

// A function or data item still in the original code or data.
#define XS_ORIGINAL(address) __asm__("_xs_at_" #address)

// A variable defined in src/ that the console's binary kept at `address`, `size`
// bytes. tools/delink.py checks nothing left in the console's code or data
// reaches it, and fills the old bytes with a trap value.
#define XS_MOVED(name, address, size) static_assert(sizeof(name) == (size), #name)

#define XS_THISCALL __attribute__((thiscall))
#define XS_STDCALL __attribute__((stdcall))
