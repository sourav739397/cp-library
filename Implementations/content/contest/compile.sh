# usage: bash compile.sh dir/sol.cpp

clang++ -std=c++26 \
-include "$HOME/cp-library/Implementations/content/contest/debug.h" \
-Wall -Wextra -Wshadow -Wconversion \
-g -fsanitize=address,undefined -D_GLIBCXX_DEBUG $1 -o ${1%.*}