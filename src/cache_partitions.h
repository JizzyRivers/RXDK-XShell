// The console's record of which titles own the utility (cache) partitions, kept
// in a sector of the hard disk's partition 0.
#pragma once
#include "xshell_original.h"
#include <xtl.h>

#include "cache_search.h"

// Counts the titles with a partition, and copies their entries if `entries` has
// room. Returns an NTSTATUS.
extern "C" LONG XS_STDCALL ReadCachePartitions(CachePartition* entries, DWORD size,
                                              DWORD* count) XS_REPLACE(000a0f5f);
// Takes a title's partition away from it.
extern "C" LONG XS_STDCALL ForgetCachePartition(DWORD titleId) XS_REPLACE(000a0e69);
