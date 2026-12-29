/* Names the RXDK libraries refer to but do not define. */

/* libxapi's cancelio.c calls this; the kernel only exports the fastcall form. */
extern void __fastcall IofCompleteRequest(void *irp, char boost);

void __cdecl IoCompleteRequest(void *irp, char boost)
{
    IofCompleteRequest(irp, boost);
}
