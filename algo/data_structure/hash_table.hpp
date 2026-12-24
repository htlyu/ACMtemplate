#ifndef ACM_DATA_STRUCTURE_HASH_TABLE
#define ACM_DATA_STRUCTURE_HASH_TABLE
struct HashTable {
    struct Node {
        u64 key;
        int value, next;
    };
    vector<int> head;
    vector<Node> nodes;

    inline static mt19937_64 gen{
        u64(chrono::steady_clock::now().time_since_epoch().count())};
    u64 mul;
    HashTable(int n, u64 seed = gen()) : head(n), mul(seed | 1) {
        assert(n > 0);
        nodes.reserve(n + 1);
        nodes.emplace_back();
    }
    int bucket(u64 x) const { return u128(x * mul) * head.size() >> 64; }
    int find(u64 x) const {
        for (int i = head[bucket(x)]; i; i = nodes[i].next)
            if (nodes[i].key == x) return i;
        return 0;
    }
    bool contains(u64 x) const { return find(x); }
    int get(u64 x) const { return nodes[find(x)].value; }
    int& operator[](u64 x) {
        if (int i = find(x)) return nodes[i].value;
        int n = ssize(nodes);
        nodes.emplace_back(x, 0, exchange(head[bucket(x)], n));
        if (n > ssize(head)) {
            head.assign(head.size() * 2, 0);
            for (int i = 1; i < ssize(nodes); ++i)
                nodes[i].next = exchange(head[bucket(nodes[i].key)], i);
        }
        return nodes.back().value;
    }
    void clear() {
        if (nodes.size() * 4 >= head.size())
            ranges::fill(head, 0);
        else
            for (auto& a : nodes) head[bucket(a.key)] = 0;
        nodes.resize(1);
    }
};
#endif
