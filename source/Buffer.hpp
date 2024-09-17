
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
    Buffer (const double * const array, int size);

    double * begin();
    const double * begin() const;
    const double * cbegin() const;

    double * end();
    const double * end() const;
    const double * cend() const;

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

private:
    std::vector<double> values;
};

Buffer operator* (const Buffer & b, double m);
Buffer operator* (double m, const Buffer & b);

} // namespace lst

#endif
