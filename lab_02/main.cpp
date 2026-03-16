#include <iostream>
#include <vector>
#include <list>
#include <string>
#include "set.h"

void TestConstructors();
void TestAssignments();
void TestElementOps();
void TestSetOps();
void TestSetRelations();
void TestIterators();

int main() 
{
    TestConstructors();
    std::cout << "===============================\n";

    TestAssignments();
    std::cout << "===============================\n";

    TestElementOps();
    std::cout << "===============================\n";

    TestSetOps();
    std::cout << "===============================\n";

    TestSetRelations();
    std::cout << "===============================\n";

    TestIterators();
    std::cout << "===============================\n";
}

void TestConstructors() 
{
    std::cout << "[Конструкторы]\n";

    Set<int> empty;
    std::cout << "empty = " << empty << "\n";

    Set<int> il{1,2,3};
    std::cout << "initializer_list -> " << il << "\n";

    int arr[] = {5,4,3,2,1};
    Set<int> fromArray(5, arr);
    std::cout << "array -> " << fromArray << "\n";

    double darr[] = {1.1,2.2,3.3};
    Set<int> fromDoubleArray(3, darr);
    std::cout << "array<U> -> " << fromDoubleArray << "\n";

    Set<int> copy(fromArray);
    std::cout << "copy -> " << copy << "\n";

    Set<int> moved(Set<int>{7,8,9});
    std::cout << "move -> " << moved << "\n";

    std::vector<int> vec{10,20,30};
    Set<int> fromRange(vec);
    std::cout << "container -> " << fromRange << "\n";

    Set<int> fromIter(vec.begin(), vec.end());
    std::cout << "iterators -> " << fromIter << "\n";
}

void TestAssignments() 
{
    std::cout << "[Присваивания]\n";

    Set<int> a{1,2,3};
    Set<int> b{4,5,6};

    a = b;
    std::cout << "a = b -> " << a << "\n";

    Set<int> c{7,8,9};
    a = std::move(c);
    std::cout << "a = move(c) -> " << a << "\n";

    a = {11,22,33};
    std::cout << "a = { 11 22 33 } -> " << a << "\n";

    std::vector<int> vec{100,200,300};
    a = vec;
    std::cout << "a = vector -> " << a << "\n";

    Set<double> dset{1.1,2.2,3.3};
    a = dset;
    std::cout << "a = double set -> " << a << "\n";

    a = std::move(dset);
    std::cout << "a = move(double set) -> " << a << "\n";

    a = std::initializer_list<double>{4.4,5.5};
    std::cout << "a = {4.4, 5.5} -> " << a << "\n";
}

void TestElementOps() 
{
    std::cout << "[Операции с элементами]\n";

    Set<int> s{2,4,6};
    std::cout << "s = " << s << "\n";

    std::cout << "Contains(4) -> " << s.Contains(4) << "\n";
    std::cout << "Contains(5) -> " << s.Contains(5) << "\n";

    s.Add(8);
    std::cout << "Add(8) -> " << s << "\n";

    s += 10;
    std::cout << "s += 10 -> " << s << "\n";

    s + 12;
    std::cout << "s + 12 -> " << s << "\n";

    s.Erase(4);
    std::cout << "Erase(4) -> " << s << "\n";

    s -= 2;
    std::cout << "s -= 2 -> " << s << "\n";

    s - 6;
    std::cout << "s - 6 -> " << s << "\n";

    !s;
    std::cout << "!s -> " << s << " empty=" << s.IsEmpty() << "\n";
}

void TestSetOps() 
{
    std::cout << "[Операции над множествами]\n";

    Set<int> A{1,2,3,4,5};
    Set<int> B{3,4,5,6,7};

    std::cout << "A = " << A << "\n";
    std::cout << "B = " << B << "\n";

    auto u = A.Union(B);
    std::cout << "Union(A,B) -> " << u << "\n";

    A = {1,2,3,4,5};
    A |= B;
    std::cout << "A |= B -> " << A << "\n";

    A = {1,2,3,4,5};
    A += B;
    std::cout << "A += B -> " << A << "\n";

    A = {1,2,3,4,5};
    auto orOp = A | B;
    std::cout << "A | B -> " << orOp << "\n";

    A = {1,2,3,4,5};
    auto plusOp = A + B;
    std::cout << "A + B -> " << plusOp << "\n";

    A = {1,2,3,4,5};
    auto i = A.Intersection(B);
    std::cout << "Intersection(A,B) -> " << i << "\n";

    A = {1,2,3,4,5};
    A &= B;
    std::cout << "A &= B -> " << A << "\n";

    A = {1,2,3,4,5};
    A *= B;
    std::cout << "A *= B -> " << A << "\n";

    A = {1,2,3,4,5};
    auto andOp = A & B;
    std::cout << "A & B -> " << andOp << "\n";

    A = {1,2,3,4,5};
    auto mulOp = A * B;
    std::cout << "A * B -> " << mulOp << "\n";

    A = {1,2,3,4,5};
    auto d = A.Difference(B);
    std::cout << "Difference(A,B) -> " << d << "\n";

    A = {1,2,3,4,5};
    A -= B;
    std::cout << "A -= B -> " << A << "\n";

    A = {1,2,3,4,5};
    auto subOp = A - B;
    std::cout << "A - B -> " << subOp << "\n";

    A = {1,2,3,4,5};
    auto s = A.SymmetricDifference(B);
    std::cout << "SymmetricDifference(A,B) -> " << s << "\n";

    A = {1,2,3,4,5};
    A ^= B;
    std::cout << "A ^= B -> " << A << "\n";

    A = {1,2,3,4,5};
    auto xorOp = A ^ B;
    std::cout << "A ^ B -> " << xorOp << "\n";
}

void TestSetRelations() 
{
    std::cout << "[Отношения множеств]\n";

    Set<int> X{1,2,3};
    Set<int> Y{1,2,3};
    Set<int> Z{1,2,3,4};

    std::cout << "X = " << X << "\n";
    std::cout << "Y = " << Y << "\n";
    std::cout << "Z = " << Z << "\n";

    std::cout << "X == Y -> " << (X == Y) << "\n";
    std::cout << "X != Z -> " << X.IsNotEqual(Z) << "\n";
    std::cout << "X < Z -> " << X.IsLess(Z) << "\n";
    std::cout << "X <= Z -> " << X.IsLessOrEqual(Z) << "\n";
    std::cout << "Z > X -> " << Z.IsGreater(X) << "\n";
    std::cout << "Z >= X -> " << Z.IsGreaterOrEqual(X) << "\n";

    std::cout << "X subset Z -> " << X.IsSubSetOf(Z) << "\n";
    std::cout << "Z superset X -> " << Z.IsSuperSetOf(X) << "\n";
}

void TestIterators() 
{
    std::cout << "[Итераторы]\n";

    Set<int> S{1,2,3,4,5};
    std::cout << "S = " << S << "\n";

    std::cout << "forward: ";
    for (auto it = S.begin(); it != S.end(); ++it)
        std::cout << *it << " ";
    std::cout << "\n";

    std::cout << "reverse: ";
    for (auto it = S.rbegin(); it != S.rend(); ++it)
        std::cout << *it << " ";
    std::cout << "\n";
}