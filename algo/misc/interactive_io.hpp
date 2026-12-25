#ifndef ACM_MISC_INTERACTIVE_IO
#define ACM_MISC_INTERACTIVE_IO
// 交互题读写：一次读一行回复，每发一行就立刻送出。
struct InteractiveIo
{
  istream& in = cin;
  ostream& out = cout;
  // 读一整行，依次拆给各个变量，参数个数和类型随意。
  bool read_line(auto&... values)
  {
    string s;
    if (!getline(in, s)) return false;
    // 每行都用新的 row，上一行的读取错误不会影响这一行。
    istringstream row(move(s));
    // 相当于 row >> a >> b，每一项都读成功才返回 true。
    return bool((row >> ... >> values));
  }
  // 输出一行，各项之间加空格。rest 里的每一项各做一遍。
  void send(const auto& first, const auto&... rest)
  {
    out << first;
    ((out << ' ' << rest), ...);
    // endl 除了换行还会刷新，对方才能马上收到。
    out << endl;
  }
};
#endif
