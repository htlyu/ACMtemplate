#ifndef ACM_GRAPH_RADIX_HEAP
#define ACM_GRAPH_RADIX_HEAP
// 基数堆：弹出的距离不会变小时才能用。距离相同则后进先出。
struct RadixHeap
{
  // 0 号桶放距离等于 last 的点。其余 240 个桶对应十六进制的
  // 16 个位置，每个位置 15 种数字（1 到 15）。
  // 点号用 32 位存，省内存。
  vector<int32_t> b[241];
  // d[v] 是 v 当前的距离，in[v] 表示 v 还在堆里。
  vector<int>& d;
  vector<char> in;
  // last 是当前的最小距离，之后放进来的都不能比它小。
  int last = 0;

  explicit RadixHeap(vector<int>& d) : d(d), in(d.size()) {}
  void push(int v, int x)
  {
    in[v] = 1;
    d[v] = x;
    // 把 x 和 last 写成十六进制，j 是最高的不同位（个位为 0），
    // digit 是 x 在这一位的数字。x 更大，所以 digit 不会是 0。
    int j = ((int)bit_width((u64)(last ^ x)) - 1) / 4;
    int digit = x >> (4 * j) & 15;
    b[x == last ? 0 : 15 * j + digit].push_back(v);
  }
  int pop()
  {
    for (int i = 1;;)
    {
      // 0 号桶里都是最近的点，从末尾取。in 为 0 的是旧记录。
      while (!b[0].empty())
      {
        int v = b[0].back();
        b[0].pop_back();
        if (!in[v]) continue;
        in[v] = 0;
        return v;
      }
      // 0 号桶空了，找下一个非空桶。全空就复位，返回 0。
      while (i < 241 && b[i].empty()) ++i;
      if (i == 241) return last = 0;
      // 倒着扫，每个点只留最后放入的一份，旧的改成 0。同时求最小值。
      last = LLONG_MAX;
      for (auto& v : b[i] | views::reverse)
      {
        if (in[v]) last = min(last, d[v]);
        else v = 0;
        // v 刚改成 0 时，这句只是清 in[0]，没有影响。
        in[v] = 0;
      }
      // last 变了，按原来的先后重新分桶，都会落到编号更小的桶。
      for (int v : b[i])
        if (v) push(v, d[v]);
      b[i].clear();
      // 桶占的内存太大就还回去。
      if (b[i].capacity() > d.size() / 241) b[i] = vector<int32_t>();
    }
  }
};
#endif
