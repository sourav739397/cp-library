# usage: bash test.sh dir/sol.cpp
# compile need
# runs dir/*.in, compares with *.out

cd $(dirname $1)
e=$(basename $1 .cpp)

for i in *.in; do
	echo "== $i"
	ASAN_OPTIONS=handle_abort=1 timeout 5 ./$e < $i > o
	diff -y -W69 o ${i%in}out > w && echo AC || cat w
done
rm o w