// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#include <LST/Buffer.hpp>
#include <cassert>
#include <limits>

namespace lst
{

Buffer::Buffer() {}

Buffer::Buffer (int size)
:values (static_cast<std::size_t> (size), 0.)
{}

Buffer::Buffer (int size, double value)
:values (static_cast<std::size_t> (size), value)
{}

Buffer::Buffer (std::initializer_list<double> values_)
:values (values_)
{}

Buffer::Buffer (const double * const array, int size)
:values (static_cast<std::size_t> (size))
{
    for (int i=0; i<size; ++i) values [static_cast<std::size_t> (i)] = * (array + i);
}

Buffer::iterator Buffer::begin()
{
    return values.begin();
}

Buffer::const_iterator Buffer::begin() const
{
    return values.begin();
}

Buffer::const_iterator Buffer::cbegin() const
{
    return values.cbegin();
}

Buffer::iterator Buffer::end()
{
    return values.end();
}

Buffer::const_iterator Buffer::end() const
{
    return values.end();
}

Buffer::const_iterator Buffer::cend() const
{
    return values.cend();
}

double & Buffer::operator[] (int i)
{
    return values [static_cast<std::size_t> (i)];
}

double const & Buffer::operator[] (int i) const
{
    return values [static_cast<std::size_t> (i)];
}

void Buffer::push_back (double value)
{
    assert (this->size() < std::numeric_limits<int>::max());
    values.push_back (value);
}

int Buffer::size() const
{
    return static_cast<int> (values.size());
}

void Buffer::resize (int newSize)
{
    values.resize (static_cast<std::size_t> (newSize));
}

void Buffer::resize (int newSize, double value)
{
    values.resize (static_cast<std::size_t> (newSize), value);
}

void Buffer::assign (int newSize, double value)
{
    values.assign (static_cast<std::size_t> (newSize), value);
}

double * Buffer::data()
{
    return values.data();
}

const double * Buffer::data() const
{
    return values.data();
}

std::vector<double> & Buffer::vector()
{
    return values;
}

std::vector<double> const & Buffer::vector() const
{
    return values;
}

void Buffer::append (Buffer const & b)
{
    // consider if throwing an exception is more appropriate:
    assert (b.size() <= std::numeric_limits<int>::max() - this->size());
    values.insert (values.end(), b.begin(), b.end());
}

void Buffer::shrink_to_fit()
{
    values.shrink_to_fit();
}

void Buffer::zero()
{
    for (auto & v : values) v = 0;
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

} // namespace lst
