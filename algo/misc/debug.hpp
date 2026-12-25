#ifndef ACM_MISC_DEBUG
#define ACM_MISC_DEBUG
// 打印行号、表达式和它的值。编译时加 -DLOCAL 才生效。
#ifdef LOCAL
// #x 会把你写的表达式原样变成文字。
#define DBG(x) (cerr << "[" << __LINE__ << "] " << #x << " = " << (x) << '\n')
#else
// 提交时没有 LOCAL，整句什么都不做，x 也不会被计算。
#define DBG(x) ((void)0)
#endif
#endif
