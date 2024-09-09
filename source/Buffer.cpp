
#include "Buffer.hpp"

namespace lst
{

Buffer::Buffer() {}

Buffer::Buffer (int size)
:values (static_cast<size_t> (size))
{}

Buffer::Buffer (int size, double value)
:values (static_cast<size_t> (size), value)
{}

Buffer::Buffer (std::initializer_list<double> values)
:values (values)
{}

Buffer::Buffer (std::vector<double> const & values)
:values (values)
{}

Buffer::Buffer (std::vector<double> && values)
:values (std::move(values))
{}

Buffer::Buffer (const double * const array, int size)
:values (static_cast<size_t> (size))
{
    for (int i=0; i<size; ++i) values [static_cast<size_t> (i)] = * (array + i);
}

std::vector<double>::iterator Buffer::begin()
{
    return values.begin();
}

std::vector<double>::const_iterator Buffer::begin() const
{
    return values.begin();
}

std::vector<double>::iterator Buffer::end()
{
    return values.end();
}

std::vector<double>::const_iterator Buffer::end() const
{
    return values.end();
}

double & Buffer::operator[] (int i)
{
    return values [static_cast<size_t> (i)];
}

double const & Buffer::operator[] (int i) const
{
    return values [static_cast<size_t> (i)];
}

int Buffer::size() const
{
    return static_cast<int> (values.size());
}

void Buffer::resize (int newSize)
{
    values.resize (static_cast<size_t> (newSize));
}

void Buffer::resize (int newSize, double value)
{
    values.resize (static_cast<size_t> (newSize), value);
}

void Buffer::assign (int newSize, double value)
{
    values.assign (static_cast<size_t> (newSize), value);
}

double * Buffer::data()
{
    return values.data();
}

const double * Buffer::data() const
{
    return values.data();
}

void Buffer::append (Buffer const & b)
{
    values.insert (values.end(), b.begin(), b.end());
}

Buffer operator* (const Buffer & b, double m)
{
    Buffer product {b};
    for (auto & x : product) x *= m;
    return product;
}
Buffer operator* (double m, const Buffer & b)
{
    Buffer product {b};
    for (auto & x : product) x *= m;
    return product;
}

/*
Buffer::Buffer() {}

Buffer::Buffer (int size)
:std::vector<double> (static_cast<size_t> (size))
{}

Buffer::Buffer (int size, double value)
:std::vector<double> (static_cast<size_t> (size), value)
{}

double & Buffer::operator[] (int i)
{
    return std::vector<double>::operator[](static_cast<size_t> (i));
}

double const & Buffer::operator[] (int i) const
{
    return std::vector<double>::operator[](static_cast<size_t> (i));
}

int Buffer::size() const
{
    return static_cast<int> (std::vector<double>::size());
}

void Buffer::resize (int newSize)
{
    std::vector<double>::resize (static_cast<size_t> (newSize));
}

void Buffer::resize (int newSize, double value)
{
    std::vector<double>::resize (static_cast<size_t> (newSize), value);
}

void Buffer::assign (int newSize, double value)
{
    std::vector<double>::assign (static_cast<size_t> (newSize), value);
}
*/

} // namespace lst
