#ifndef SMO_ARRIVALLAW_H
#define SMO_ARRIVALLAW_H

#include <random>

class ArrivalLaw {
    public:
    virtual ~ArrivalLaw() = default;
    virtual double nextInterval(std::mt19937& gen) const = 0;
    virtual const char* name() const = 0;
};

class UniformArrivalLaw : public ArrivalLaw {
    public:
    UniformArrivalLaw(double min, double max);
    double nextInterval(std::mt19937 &gen) const override;
    const char* name() const override;
    private:
    double m_min;
    double m_max;
};

class ExponentialArrivalLaw : public ArrivalLaw {
    public:
    explicit ExponentialArrivalLaw(double mean);
    double nextInterval(std::mt19937 &gen) const override;
    const char* name() const override;
    private:
    double m_mean;
};

#endif //SMO_ARRIVALLAW_H