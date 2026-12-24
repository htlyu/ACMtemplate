#ifndef ACM_MISC_DEBUG
#define ACM_MISC_DEBUG
// 本地调试加 -DLOCAL，提交时不求值。
#ifdef LOCAL
#define DBG(x) (cerr << "[" << __LINE__ << "] " << #x << " = " << (x) << '\n')
#else
#define DBG(x) ((void)0)
#endif
#endif
