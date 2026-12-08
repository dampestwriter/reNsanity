typedef unsigned int u32; typedef unsigned long long u64;
#define WASI_ENOSYS 52u
u32 __imported_wasi_snapshot_preview1_fd_close(u32 fd) { (void)fd; return WASI_ENOSYS; }
u32 __imported_wasi_snapshot_preview1_fd_seek(u32 fd, u64 offset, u32 whence, u32 out) { (void)fd; (void)offset; (void)whence; (void)out; return WASI_ENOSYS; }
u32 __imported_wasi_snapshot_preview1_fd_write(u32 fd, u32 iovs, u32 iovs_len, u32 out) { (void)fd; (void)iovs; (void)iovs_len; (void)out; return WASI_ENOSYS; }
