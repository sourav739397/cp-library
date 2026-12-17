# usage: bash stress.sh dir/wrong.cpp
# needs gen.cpp and slow.cpp in the same dir
set -e

cd $(dirname $1)
g++ -std=c++26 -O2 $(basename $1) -o B
g++ -std=c++26 -O2 gen.cpp -o gen
g++ -std=c++26 -O2 slow.cpp -o A

for ((i=1;;i++)); do
	echo $i
	./gen $i > in
	./A < in > o1
	./B < in > o2
	diff o1 o2 || break
done