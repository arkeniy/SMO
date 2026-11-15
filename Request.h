#ifndef SMO_REQUEST_H
#define SMO_REQUEST_H
#include <ostream>

class PriorityBase {
    public:
    virtual ~PriorityBase() = default;
    virtual int weight() const = 0;
    virtual const char* name() const = 0;
};

class LowPriority : public PriorityBase {
    public:
    int weight() const override {
        return 0;
    }
    const char* name() const override {
        return "низкий";
    }
};

class MediumPriority : public PriorityBase {
    public:
    int weight() const override {
        return 1;
    }
    const char* name() const override {
        return "средний";
    }
};

class HighPriority : public PriorityBase {
    public:
    int weight() const override {
        return 2;
    }
    const char* name() const override {
        return "высокий";
    }
};

class Request {
    public:
    enum class Priority {Low, Medium, High};
    Request();
    Request(int id, double arrivalTime, Priority priority = Priority::Low);
    Request(const Request& other);
    ~Request();
    int getId()const;
    double getArrivalTime() const;
    const PriorityBase* getPriority() const;

private:
    static const PriorityBase* choose(Priority level);
    int m_id;
    double m_arrivalTime;
    const PriorityBase* m_priority;
};

std::ostream& operator<<(std::ostream& os, const Request& req);

#endif //SMO_REQUEST_H