#ifndef tensor_H
#define tensor_H
#include <vector>
#include <cstddef>
#include <stdexcept>
// A tensor represents scalars, vectors, matrices, and higher-dimensional arrays.
// An empty shape {} creates a rank-zero scalar with one element.
// A shape with any zero-length axis creates a tensor with zero elements.
// Rank is the number of axes, equal to the number of entries in the shape vector.
// Shape stores the length of each axis.
// Size is the total number of values stored in the tensor.
// Data stores the tensor's values in a flat vector.
template <typename T>
class tensor
{

private:
    std::vector<T> data;
    std::vector<std::size_t> shape_;
public:
tensor(std::vector<std::size_t> dimension ){
    this->shape_=dimension;
    std::size_t total=1;
    for(std::size_t i=0;i<shape_.size();i++){
        total*=shape_[i]; 
    }
   data.resize(total);
   

}

private:
//return a value in the tensor for given positon
// Private helper
std::size_t flatIndex(const std::vector<std::size_t>& coordinates) const {
    if (coordinates.size() != shape_.size()) {
        throw std::out_of_range("Wrong number of coordinates");
    }

    std::size_t offset = 0;

    // TODO: Loop over each axis.
    for(std::size_t axis=0;axis<shape_.size();axis++){
        const std::size_t axisLength= shape_[axis];
        const std::size_t coordinate=coordinates[axis];
        if(coordinate>=axisLength){
            throw std::out_of_range("This coordinate is out of range");
        }
        //row major order index formula 
        offset=offset*axisLength+coordinate;
    }

    // 1. Reject a coordinate at or beyond that axis's length.
    // 2. Update offset using the line below.

    return offset;
}
public:
typename std::vector<T>::reference
at(const std::vector<std::size_t>& coordinates) {
    return data.at(flatIndex(coordinates));
}
void reshape(const std::vector<std::size_t> &newShape)
{
    // calculate the element count for newshape
    std::size_t newCount = 1;
    for (std::size_t axisLength : newShape)
    {
        newCount *= axisLength;
    }
    // compare element count with current element count
    if (data.size() != newCount)
    {
        throw std::invalid_argument("Reshape must preserve the element count");
    }
    else
    {
        this->shape_ = newShape;
    };
};
void flatten(){
    reshape({size()});

};
std::size_t size() const {
  //returns the total number of elements in the tensor
    return this->data.size();
}
const std::vector<std::size_t>& shape() const{
    //returns the length of each axis stored in the tensor 
    return shape_;
}

std::size_t dim() const{
//returns the number of axis declared within the tensor 
return shape_.size();
}

const std::vector<T>& values() const{
    //returns the data stored within the tensor in a flat vector 
    return data;
}

};


#endif