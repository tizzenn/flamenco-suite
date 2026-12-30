#pragma once

#include "flamenco/Types.hpp"

#include <optional>
#include <span>
#include <string_view>
#include <vector>

namespace flamenco {

struct PaloFamily {
    FamilyId id;
    std::string name;
    std::string description;
};

class PaloCatalog {
public:
    PaloCatalog();

    [[nodiscard]] std::span<const PaloFamily> families() const noexcept;
    [[nodiscard]] std::span<const PaloProfile> palos() const noexcept;
    [[nodiscard]] const PaloProfile* find(std::string_view id) const noexcept;
    [[nodiscard]] std::vector<const PaloProfile*> inFamily(std::string_view familyId) const;

private:
    std::vector<PaloFamily> families_;
    std::vector<PaloProfile> palos_;
};

} // namespace flamenco
