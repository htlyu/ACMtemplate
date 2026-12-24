void run(int mode) {
    int n = mode == 0 ? 1000000 : 3000000;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; ++i)
        a[i] = mode == 0 ? (int)rng() : mode == 1 ? 5 : i < n / 2 ? i : n - i;
    watch.start();
    CartesianTree t(a);
    watch.stop();
    consume(t.root);
    consume(t.left);
    consume(t.right);
}
