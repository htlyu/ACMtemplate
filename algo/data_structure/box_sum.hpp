#ifndef ACM_DATA_STRUCTURE_BOX_SUM
#define ACM_DATA_STRUCTURE_BOX_SUM
// 离线求多个长方体内的点权和，边界上的点也算。p 要排序，所以复制一份。
inline vector<int> box_sum(vector<array<int, 4>> p, const vector<array<int, 6>>& q)
{
  // 点和小询问放在一起。小询问问的是：横坐标不超过 x、纵坐标不超过 y、
  // z 排名在 l+1 到 r 的点权和，乘 w（1 或 -1）后加进第 id 个答案。
  // 点的 id 是 -1，w 是点权，z 排名是 r。
  struct Node
  {
    int x, y, l, r, id, w;
  };
  int n = p.size(), m = q.size();
  // z 离散化：点按 z 排序，第 i 个点的排名就是 i+1。
  ranges::sort(p, {}, [](auto& t) { return t[2]; });
  vector<int> zs(n), bit(n + 1), ans(m);
  vector<Node> a;
  a.reserve(n + 4 * m);
  for (int i = 0; i < n; i++)
  {
    auto [x, y, z, w] = p[i];
    zs[i] = z;
    a.push_back({x, y, i, i + 1, -1, w});
  }
  // 每个长方体拆成四个小询问，和二维前缀和一样两加两减。
  for (int i = 0; i < m; i++)
  {
    auto [x1, y1, z1, x2, y2, z2] = q[i];
    int l = ranges::lower_bound(zs, z1) - zs.begin();
    int r = ranges::upper_bound(zs, z2) - zs.begin();
    a.push_back({x2, y2, l, r, i, 1});
    a.push_back({x1 - 1, y2, l, r, i, -1});
    a.push_back({x2, y1 - 1, l, r, i, -1});
    a.push_back({x1 - 1, y1 - 1, l, r, i, 1});
  }
  // 稳定排序保证 x 相同时点仍在询问前面。
  ranges::stable_sort(a, {}, &Node::x);
  // 按 z 排名建树状数组。换题改这里：add 是加点，sum 是前缀和。
  auto add = [&](int i, int v)
  {
    for (; i <= n; i += i & -i) bit[i] += v;
  };
  auto sum = [&](int i)
  {
    int s = 0;
    for (; i; i -= i & -i) s += bit[i];
    return s;
  };
  // 处理 [l, r)：进来时按 x 排好，出去时按 y 排好。
  vector<Node> tmp(a.size());
  auto cdq = [&](auto&& self, int l, int r) -> void
  {
    if (r - l <= 1) return;
    int mid = (l + r) / 2, i = l;
    self(self, l, mid);
    self(self, mid, r);
    // 左半的 x 不大于右半，只算左半的点对右半询问的贡献。
    // 两半都按 y 排好了，用双指针把 y 不超过询问的点加进树状数组。
    for (int j = mid; j < r; j++)
    {
      if (a[j].id < 0) continue;
      for (; i < mid && a[i].y <= a[j].y; i++)
        if (a[i].id < 0) add(a[i].r, a[i].w);
      ans[a[j].id] += a[j].w * (sum(a[j].r) - sum(a[j].l));
    }
    // 把刚才加的点减回去，树状数组恢复全 0。
    while (i-- > l)
      if (a[i].id < 0) add(a[i].r, -a[i].w);
    // 按 y 归并，交给上一层用。
    ranges::merge(a.begin() + l, a.begin() + mid, a.begin() + mid, a.begin() + r,
                  tmp.begin() + l, {}, &Node::y, &Node::y);
    copy(tmp.begin() + l, tmp.begin() + r, a.begin() + l);
  };
  cdq(cdq, 0, a.size());
  return ans;
}
#endif
