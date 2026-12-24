void run(int mode) {
    int n = mode == 0 ? 145000 : mode == 1 ? 57 : 190000;
    vector<vector<int>> input(n), output(n);
    int ps[] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};
    int mult[] = {7, 5, 3, 2, 1, 1, 1, 1, 1, 1, 1, 1};
    for (auto& f : input) {
        if (!mode) {
            for (int i = 0; i < 6; i++)
                f.insert(f.end(), rng() % (i == 0 ? 5 : i == 1 ? 4 : 2), ps[i]);
        } else if (mode == 1) {
            int shift = rng() % 12;
            for (int i = 0; i < 12; i++) {
                int j = (i + shift) % 12;
                f.insert(f.end(), mult[j], ps[j]);
            }
        } else
            f.assign(rng() % 63, 2);
    }
    watch.start();
    for (int i = 0; i < n; i++) output[i] = divisors_from_factors(input[i]);
    watch.stop();
    consume(output);
}
