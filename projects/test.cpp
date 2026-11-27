#include <iostream>
#include "tensor.h"
#include <cassert>

int main()
{

    tensor<int> t({2, 3});
    std::cout << t.size() << std::endl;
    const std::vector<std::size_t> expectedShape{2, 3};
    // checking tensor class for different use cases
    tensor<int> matrix(expectedShape);
    assert(matrix.shape() == expectedShape);
    assert(matrix.dim() == 2);
    assert(matrix.size() == 6);
    assert(matrix.values() == std::vector<int>(6, 0));

    const std::vector<std::size_t> emptyShape{2, 0, 3};
    tensor<int> empty(emptyShape);
    assert(empty.shape() == emptyShape);
    assert(empty.dim() == 3);
    assert(empty.size() == 0);
    assert(empty.values().empty());

    tensor<int> scalar(std::vector<std::size_t>{});
    assert(scalar.shape().empty());
    assert(scalar.dim() == 0);
    assert(scalar.size() == 1);
    assert(scalar.values().at(0) == 0);
    // Checking index method and whether it throws error for out of range coordinates
    //  Verify that writing through at() updates the expected flat position.
    tensor<int> line({4});
    line.at({2}) = 7;
    assert(line.at({2}) == 7);
    assert(line.values().at(2) == 7);

    matrix.at({1, 2}) = 10;
    assert(matrix.at({1, 2}) == 10);
    assert(matrix.values().at(5) == 10); // 1 * 3 + 2

    tensor<int> cube({2, 3, 4});
    cube.at({1, 0, 2}) = 9;
    assert(cube.at({1, 0, 2}) == 9);
    assert(cube.values().at(14) == 9); // (1 * 3 + 0) * 4 + 2

    // Verify that a bad coordinate and a wrong coordinate count both throw.
    for (const auto &coordinates :
         std::vector<std::vector<std::size_t>>{{0, 3}, {1}})
    {
        bool threw = false;
        try
        {
            matrix.at(coordinates);
        }
        catch (const std::out_of_range &)
        {
            threw = true;
        }
        assert(threw);
    }
    // test valid reshape that preserves established data
    matrix.reshape({3, 2});
    // test invalid reshape parameter
    //  matrix.reshape({4,2});

    // Verify that flatten() gives the tensor one axis and preserves the order of its values.
    const auto before = matrix.values();
    matrix.flatten();
    assert(matrix.dim() == 1);
    assert(matrix.shape().at(0) == before.size());
    assert(matrix.values() == before);
    matrix.at({0}) = 10;
    std::cout << matrix.at({0}) << std::endl;
    std::cout << matrix.at({1}) << std::endl;
}