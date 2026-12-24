#ifndef ACM_MISC_INTERACTIVE_IO
#define ACM_MISC_INTERACTIVE_IO
struct InteractiveIo {
    istream& in = cin;
    ostream& out = cout;
    bool read_line(auto&... values) {
        string s;
        if (!getline(in, s)) return false;
        istringstream row(move(s));
        return bool((row >> ... >> values));
    }
    void send(const auto& first, const auto&... rest) {
        out << first;
        ((out << ' ' << rest), ...);
        out << endl;
    }
};
#endif
