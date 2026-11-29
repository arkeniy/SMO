#include "ArrivalLaw.h"

UniformArrivalLaw::UniformArrivalLaw(double min, double max) : m_min(min), m_max(max){}

double UniformArrivalLaw::nextInterval(std::mt19937 &gen) const {
    std::uniform_real_distribution<> dist(m_min, m_max);
    return dist(gen);
}

const char* UniformArrivalLaw::name() const {
    return "равномерный";
}

ExponentialArrivalLaw::ExponentialArrivalLaw(double mean) : m_mean(mean){}

double ExponentialArrivalLaw::nextInterval(std::mt19937 &gen) const {
    std::exponential_distribution<> dist(1.0 / m_mean);
    return dist(gen);
}

const char* ExponentialArrivalLaw::name() const {
    return "эскпоненциальный";
}


