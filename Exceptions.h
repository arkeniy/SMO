#ifndef SMO_EXCEPTIONS_H
#define SMO_EXCEPTIONS_H

#include <exception>

class QueueException : public std::exception {
    public:
    const char* what() const noexcept override {
        return "Очередь пуста";
    }
};

class ConfigException : public std::exception {
    public:
    ConfigException(const char* message) : m_message(message) {}
    const char* what() const noexcept override {
        return m_message;
    }
    private:
    const char* m_message;
};

class ParamException : public std::exception {
    public:
    ParamException(const char* message) : m_message(message) {}
    const char* what() const noexcept override {
        return m_message;
    }
    private:
    const char* m_message;
};

#endif //SMO_EXCEPTIONS_H