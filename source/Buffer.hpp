
#ifndef LST_Buffer_hpp
#define LST_Buffer_hpp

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
    explicit Buffer (std::vector<double> const & values);
    explicit Buffer (std::vector<double> && values);
    Buffer (const double * const array, int size);
    std::vector<double>::iterator begin();
    std::vector<double>::const_iterator begin() const;
    std::vector<double>::iterator end();
    std::vector<double>::const_iterator end() const;
    double & operator[](int index);
    double const & operator[](int index) const;
    int size() const;
    void resize (int newSize);
    void resize (int newSize, double value);
    void assign (int newSize, double value);
    double * data();
    const double * data() const;
    void append (Buffer const &);
    // void insert (std::vector<double>::const_iterator pos, std::vector<double>::iterator first, std::vector<double>::iterator last);
    // void insert (std::vector<double>::const_iterator pos, std::vector<double>::const_iterator first, std::vector<double>::const_iterator last);

private:
    std::vector<double> values;
};

Buffer operator* (const Buffer & b, double m);
Buffer operator* (double m, const Buffer & b);

/*
class Buffer : public std::vector<double>
{
public:
    Buffer ();
    Buffer (int size);
    Buffer (int size, double value);
    double & operator[](int index);
    double const & operator[](int index) const;
    int size() const;
    void resize (int newSize);
    void resize (int newSize, double value);
    void assign (int newSize, double value);
};
 */

} // namespace lst

#endif
