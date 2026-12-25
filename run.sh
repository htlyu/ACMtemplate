#!/bin/bash
# ./run.sh a     查错编译，跑 a 的全部样例
# ./run.sh a f   按 -O2 编译再跑，看用时
# ./run.sh a s   对拍：gen.cpp 造数据，slow.cpp 是暴力
ulimit -s hard
shopt -s nullglob
export ASAN_OPTIONS=detect_leaks=0 TIMEFORMAT=%Rs
F="-std=gnu++20 -O2"
D="-std=gnu++20 -O1 -g -DLOCAL -Wall -Wextra -Wshadow=local
-D_GLIBCXX_DEBUG -fsanitize=address,undefined
-fno-sanitize-recover=all"

# 源码没改过就不重新编译
b() {
  [ $1.$2 -nt $1.cpp ] || g++ -I. $3 $1.cpp -o $1.$2 || exit 1
}

# 这一段可以不抄。./run.sh pch 预先编译头文件，以后每次编译约快一倍
if [ "$1" = pch ]; then
  mkdir -p bits/stdc++.h.gch; echo '#include <bits/stdc++.h>' > h.h
  g++ $D h.h -o bits/stdc++.h.gch/d
  g++ $F h.h -o bits/stdc++.h.gch/f; exit
fi

p=$1
if [ "$2" = s ]; then
  b $p d "$D"; b gen f "$F"; b slow f "$F"
  for i in {1..1000}; do
    ./gen.f <<< $i > s.in && ./slow.f < s.in > s.ans || exit 1
    timeout 10 ./$p.d < s.in > s.my &&
      diff -bB s.my s.ans && continue
    # 出错的数据存成样例，改完直接 ./run.sh a 重测
    mv s.in ${p}_s.in; mv s.ans ${p}_s.ans
    echo "BAD $i, see ${p}_s.in"; exit 1
  done
  echo ALL OK; exit
fi

if [ "$2" = f ]; then k=f; b $p f "$F"; else k=d; b $p d "$D"; fi
for i in $p*.in $p/*.in; do
  f=${i%.in}; a=$f.ans
  echo "== $i"
  time timeout 10 ./$p.$k < $i > $f.my ||
    { echo "EXIT $?"; continue; }
  [ -f $a ] || a=$f.out
  if [ ! -f $a ]; then cat $f.my
  elif diff -bB $f.my $a; then echo OK
  else echo "WA (< mine, > answer)"; fi
done
