// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef LST_Buffer_hpp
#define LST_Buffer_hpp

#include <initializer_list>
#include <vector>

namespace lst
{

class Buffer
{
public:

    Buffer ();
    Buffer (int size);
    Buffer (int size, double value);
    Buffer (std::initializer_list<double> values);
    Buffer (const double * const array, int size);

    typedef std::vector<double>::iterator iterator;
    typedef std::vector<double>::const_iterator const_iterator;

    iterator begin();
    const_iterator begin() const;
    const_iterator cbegin() const;

    iterator end();
    const_iterator end() const;
    const_iterator cend() const;

    double & operator[](int index);
    double const & operator[](int index) const;

    void resize (int newSize);
    void resize (int newSize, double value);

    void shrink_to_fit();

    void zero();
    void assign (int newSize, double value);

    void push_back (double value);
    void append (Buffer const &);

    int size() const;

    double * data();
    const double * data() const;

    std::vector<double> & vector();
    std::vector<double> const & vector() const;

private:
    std::vector<double> values;
};

Buffer operator* (const Buffer & b, double m);
Buffer operator* (double m, const Buffer & b);

} // namespace lst

#endif
