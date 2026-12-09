#ifndef YD_SYS_INFO_H
#define YD_SYS_INFO_H

#if defined(WINDOWS)
#ifdef LIB_SYS_INFO_API_EXPORT
#define YD_SYS_INFO_API_EXPORT __declspec(dllexport)
#else
#define YD_SYS_INFO_API_EXPORT __declspec(dllimport)
#endif
#else
#define YD_SYS_INFO_API_EXPORT __attribute__ ((visibility ("default")))
#endif

extern "C"
{

/// If encrypedSysInfo is not NULL, it should be a buffer at least 1024 bytes. It can be used for relay mode application
/// Return value indicates problem in sysInfo. NULL means no problem. If there are multiple problems, only one of them will be returned.
YD_SYS_INFO_API_EXPORT const char *genClientSysInfo(char *encryptedSysInfo);

}

#endif
