#ifndef ACM_DATA_STRUCTURE_HASH_TABLE
#define ACM_DATA_STRUCTURE_HASH_TABLE
// 哈希表：整数键对应整数值，用来代替 map 做计数。
struct HashTable
{
  // next 是同一个桶里的下一项，0 表示没有。
  struct Node
  {
    u64 key;
    int value, next;
  };
  // head[b] 是第 b 个桶的第一项在 nodes 里的下标。
  // nodes[0] 占位且值为 0，查不到的键都对应它。
  vector<int> head;
  vector<Node> nodes;

  // 用时间做随机种子，让别人没法提前造出冲突数据。
  inline static mt19937_64 gen{
      u64(chrono::steady_clock::now().time_since_epoch().count())};
  u64 mul;
  // 把最低位设为 1，保证乘数是奇数。
  HashTable(int n, u64 seed = gen()) : head(n), mul(seed | 1)
  {
    nodes.reserve(n + 1);
    nodes.emplace_back();
  }
  // 取乘积的高 32 位，再按比例缩放到 0 到桶数减一。
  int bucket(u64 x) const { return (x * mul >> 32) * head.size() >> 32; }
  int find(u64 x) const
  {
    for (int i = head[bucket(x)]; i; i = nodes[i].next)
      if (nodes[i].key == x) return i;
    return 0;
  }
  bool contains(u64 x) const { return find(x); }
  int get(u64 x) const { return nodes[find(x)].value; }
  int& operator[](u64 x)
  {
    if (int i = find(x)) return nodes[i].value;
    // 键不存在：新建一项，插到所在桶的最前面。
    int id = ssize(nodes), b = bucket(x);
    nodes.emplace_back(x, 0, head[b]);
    head[b] = id;
    // 项数超过桶数时，桶数翻倍，所有项重新分桶。
    if (id > ssize(head))
    {
      head.assign(head.size() * 2, 0);
      for (int i = 1; i < ssize(nodes); ++i)
      {
        b = bucket(nodes[i].key);
        nodes[i].next = head[b];
        head[b] = i;
      }
    }
    return nodes.back().value;
  }
  void clear()
  {
    // 项多就清空全部桶，项少就只清用过的桶。
    if (nodes.size() * 4 >= head.size()) ranges::fill(head, 0);
    else
      for (auto& a : nodes) head[bucket(a.key)] = 0;
    nodes.resize(1);
  }
};
#endif
