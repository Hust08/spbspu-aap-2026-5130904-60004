#include <exception>
#include <iostream>
#include <stdexcept>

namespace yapparov
{
  class ISeqProperty
  {
  private:
    virtual int res() const = 0;
    virtual void obr(int i) = 0;
  public:
    int operator()() const;
    void operator()(int i);
    virtual ~ISeqProperty() = default;
  };

  class MinCounter: public ISeqProperty
  {
  private:
    int min_;
    int count_;
    int res() const override;
    void obr(int i) override;
  public:
    MinCounter();
  };
}

int main()
{
  try
  {
    yapparov::MinCounter c;
    yapparov::ISeqProperty& prop = c;
    int x = 0;
    while (std::cin >> x)
    {
      if (x == 0)
      {
        std::cout << prop() << '\n';
        return 0;
      }
      prop(x);
    }
    throw std::invalid_argument("invalid x");
  }
  catch (const std::exception& e)
  {
    std::cerr << e.what() << '\n';
    return 1;
  }
}

namespace yapparov
{
  int ISeqProperty::operator()() const
  {
    return res();
  }

  void ISeqProperty::operator()(int i)
  {
    obr(i);
  }

  MinCounter::MinCounter():
    min_(0),
    count_(0)
  {}

  void MinCounter::obr(int i)
  {
    if (count_ == 0 || i < min_)
    {
      min_ = i;
      count_ = 1;
    }
    else if (i == min_)
    {
      ++count_;
    }
  }

  int MinCounter::res() const
  {
    return count_;
  }
}
