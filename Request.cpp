#include "Request.h"

namespace {
    const LowPriority LOW;
    const MediumPriority MEDIUM;
    const HighPriority HIGH;
}

Request::Request(): m_id(0), m_arrivalTime(0.0), m_priority(choose(Priority::Low)) {}
Request::Request(int id, double arrivalTime, Priority priority)
: m_id(id), m_arrivalTime(arrivalTime), m_priority(choose(priority)) {}
Request::Request(const Request& other): m_id(other.m_id), m_arrivalTime(other.m_arrivalTime), m_priority(other.m_priority) {}
Request::~Request(){}

const PriorityBase* Request::choose(Priority level) {
    switch (level) {
        case Priority::High: return &HIGH;
        case Priority::Medium: return &MEDIUM;
        case Priority::Low: return &LOW;
    }
    return &LOW;
}

int Request::getId() const {
    return m_id;
}
double Request::getArrivalTime() const {
    return m_arrivalTime;
}
const PriorityBase* Request::getPriority() const {
    return m_priority;
}
std ::ostream& operator << (std::ostream& os, const Request& req) {
    os << "Заявка №" << req.getId() << " (" << req.getPriority()->name() << ")";
    return os;
}

