/* Names the RXDK libraries refer to but do not define. */

/* libxapi's cancelio.c calls this; the kernel only exports the fastcall form. */
extern void __fastcall IofCompleteRequest(void *irp, char boost);

void __cdecl IoCompleteRequest(void *irp, char boost)
{
    IofCompleteRequest(irp, boost);
}

/* RXDK builds these __cdecl; the console's code calls its own copies __stdcall.
   delink.py sends the console's calls here (RXDK_STDCALL). The names differ from
   RXDK's so that the linker cannot quietly match one convention to the other. */
extern unsigned long __cdecl XapiSetLastNTError(long status);
extern void __cdecl XapipGetTimeZoneBias(void *bias);
extern long __cdecl MU_CreateDeviceObject(unsigned long port, unsigned long slot, void *name);
extern void __cdecl MU_CloseDeviceObject(unsigned long port, unsigned long slot);

unsigned long __stdcall XsSetLastNTError(long status)
{
    return XapiSetLastNTError(status);
}

void __stdcall XsGetTimeZoneBias(void *bias)
{
    XapipGetTimeZoneBias(bias);
}

long __stdcall XsMuCreateDeviceObject(unsigned long port, unsigned long slot, void *name)
{
    return MU_CreateDeviceObject(port, slot, name);
}

void __stdcall XsMuCloseDeviceObject(unsigned long port, unsigned long slot)
{
    MU_CloseDeviceObject(port, slot);
}
