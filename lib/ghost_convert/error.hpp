#ifndef ERROR_HPP
#define ERROR_HPP

#include <cstdint>

namespace ghost_convert::error {
enum struct path_error : std::uint8_t { not_found, not_directory };
}
#endif
