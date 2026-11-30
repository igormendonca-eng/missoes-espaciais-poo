#ifndef MISSOES_TELEMETRIA_HPP
#define MISSOES_TELEMETRIA_HPP

#include <string>

namespace missoes {

class Telemetria {
public:
    virtual ~Telemetria() = default;
    virtual std::string enviarTelemetria() const = 0;
    virtual bool possuiSinal() const noexcept = 0;
};

}  // namespace missoes

#endif

