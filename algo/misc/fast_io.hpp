#ifndef ACM_MISC_FAST_IO
#define ACM_MISC_FAST_IO
// 快速读写整数：一次搬一大块数据，再自己拆成数字。
struct FastIo
{
  static constexpr int capacity = 1 << 16;
  FILE *in, *out;
  // input 是一次读进来的一块数据，output 是攒着还没写出的数据。
  unsigned char input[capacity];
  char output[capacity];
  // pos 是下一个要读的位置，len 是 input 的有效长度，
  // used 是 output 已占用的长度。
  int pos = 0, len = 0, used = 0;
  explicit FastIo(FILE* in = stdin, FILE* out = stdout) : in(in), out(out) {}
  // 禁止复制，否则同一批输出会被写两次。
  FastIo(FastIo&&) = delete;
  ~FastIo() { flush(); }
  // 取一个字节，读完了返回 EOF。
  int get()
  {
    if (pos == len) pos = 0, len = fread(input, 1, capacity, in);
    return pos == len ? EOF : input[pos++];
  }
  // 跳过空白。读单字符操作符时也可直接调 next()。
  int next()
  {
    int c = get();
    while (c != EOF && c <= ' ') c = get();
    return c;
  }
  bool read(string& s)
  {
    int c = next();
    if (c == EOF) return false;
    s.clear();
    for (; c > ' '; c = get()) s.push_back(c);
    return true;
  }
  // 只读有符号 64 位整数，读到文件末尾时 x 不变。
  bool read(int& x)
  {
    int c = next();
    if (c == EOF) return false;
    bool neg = c == '-';
    if (neg || c == '+') c = get();
    // 从左到右拼数字，遇到分隔符或结尾就停。
    // 负号也在无符号域处理，可以读 -2^63。
    u64 v = 0;
    for (; c > ' '; c = get()) v = v * 10 + (c - '0');
    x = neg ? -v : v;
    return true;
  }
  // 把攒着的输出真正写出去。
  void flush()
  {
    fwrite(output, 1, used, out);
    fflush(out);
    used = 0;
  }
  // 写一个整数 x，再写一个字符 end。end 填 0 就只写 x。
  void write(int x, char end = '\n')
  {
    // 一个整数最多 20 个字符，加分隔符共 21，放不下就先写出。
    if (used + 21 > capacity) flush();
    used = to_chars(output + used, output + capacity - 1, x).ptr - output;
    if (end) output[used++] = end;
  }
};
#endif
