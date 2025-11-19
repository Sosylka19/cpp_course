#include <exception>
#include <string>

class FormatterException: public std::exception 
{
public:
    FormatterException(const std::string& message, std::size_t number): _errorMessage(message), _posOfError(number)
    {
        processException();
    };

    ~FormatterException() noexcept = default;
    
    void processException()
    {
        if (_errorMessage == "Invalid number")
        {
            _processedErrorMessage = "Invalid number of argument placed: " + std::to_string(_posOfError);
        }
        else if (_errorMessage == "Invalid braket")
        {
            _processedErrorMessage = "Invalid using of backets placed: " + std::to_string(_posOfError);
        }
        else if (_errorMessage == "Out of range")
        {
            _processedErrorMessage = "Out of arguments range placed: " + std::to_string(_posOfError);
        }
        else
        {
            _processedErrorMessage = "Unknown error";
        }
    }
    
    const char* what() const noexcept override
    {
        return _processedErrorMessage.c_str();
    }
private:
    const std::string& _errorMessage;
    std::string _processedErrorMessage;
    std::size_t _posOfError;
};