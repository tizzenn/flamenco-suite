#include "flamenco/PaloCatalog.hpp"

#include <initializer_list>
#include <utility>

namespace flamenco {
namespace {

std::vector<PitchClassWeight> eFlamencoMode() {
    // E Phrygian dominant as a useful starting reference, not a complete
    // description of every falseta, regional variant or melodic inflection.
    return {
        {4, 1.00F, 0.0F, false}, {5, 0.72F, 0.0F, false},
        {8, 0.92F, 0.0F, false}, {9, 0.82F, 0.0F, false},
        {11, 0.78F, 0.0F, false}, {0, 0.68F, 0.0F, false},
        {2, 0.84F, 0.0F, false}, {7, 0.22F, 0.0F, true},
        {10, 0.18F, 0.0F, true}, {3, 0.16F, 0.0F, true}
    };
}

std::vector<PitchClassWeight> aFlamencoMode() {
    // A transposed reference profile. The note weights intentionally leave
    // room for ornaments and palo-specific melodic vocabulary.
    return {
        {9, 1.00F, 0.0F, false}, {10, 0.72F, 0.0F, false},
        {1, 0.92F, 0.0F, false}, {2, 0.82F, 0.0F, false},
        {4, 0.78F, 0.0F, false}, {5, 0.68F, 0.0F, false},
        {7, 0.84F, 0.0F, false}, {0, 0.20F, 0.0F, true},
        {3, 0.18F, 0.0F, true}, {8, 0.16F, 0.0F, true}
    };
}

std::vector<CompasPosition> twelveBeatPositions(
    std::initializer_list<int> accents,
    std::initializer_list<int> secondary) {
    std::vector<CompasPosition> positions;
    positions.reserve(24);
    for (int subdivision = 0; subdivision < 24; ++subdivision) {
        const double beat = static_cast<double>(subdivision) * 0.5;
        float strength = 0.24F;
        if ((subdivision % 2) == 0) {
            strength = 0.12F;
            const int wholeBeat = subdivision / 2;
            for (const int accent : accents) {
                if (wholeBeat == accent) strength = 1.0F;
            }
            for (const int accent : secondary) {
                if (wholeBeat == accent) strength = 0.58F;
            }
        }
        positions.push_back({beat, strength, EventRole::Unknown});
    }
    return positions;
}

std::vector<CompasPosition> fourBeatPositions() {
    return {{0.0, 1.0F, EventRole::Unknown},
            {0.5, 0.32F, EventRole::Unknown},
            {1.0, 0.25F, EventRole::Unknown},
            {1.5, 0.32F, EventRole::Unknown},
            {2.0, 0.72F, EventRole::Unknown},
            {2.5, 0.32F, EventRole::Unknown},
            {3.0, 0.25F, EventRole::Unknown},
            {3.5, 0.32F, EventRole::Unknown}};
}

std::vector<CompasPosition> threeBeatPositions() {
    return {{0.0, 1.0F, EventRole::Unknown},
            {0.5, 0.32F, EventRole::Unknown},
            {1.0, 0.30F, EventRole::Unknown},
            {1.5, 0.32F, EventRole::Unknown},
            {2.0, 0.30F, EventRole::Unknown},
            {2.5, 0.32F, EventRole::Unknown}};
}
} // namespace

PaloCatalog::PaloCatalog() {
    families_ = {
        {"solea", "Soleá y cantiñas", "Palos relacionados con el ciclo de doce tiempos."},
        {"tangos", "Tangos y derivados", "Palos de compás binario o cuaternario."},
        {"fandangos", "Fandangos y abandolaos", "Familia de fandangos y formas ternarias o libres."},
        {"seguiriya", "Seguiriya", "Familia con ciclo propio de doce tiempos."},
        {"levante", "Cantes de Levante", "Tarantas, mineras y otros estilos de Levante."},
        {"otros", "Otros estilos", "Palos y formas con estructuras diversas."}
    };

    const auto twelveSolea = twelveBeatPositions({3, 6, 8, 10}, {0});
    const auto twelveBuleria = twelveBeatPositions({3, 6, 8, 10, 11}, {1});
    const auto twelveSeguiriya = twelveBeatPositions({2, 5, 8, 11}, {0, 6, 9});

    palos_ = {
        {"solea", "Soleá", "solea", MeterKind::TwelveBeat, 12.0, eFlamencoMode(), twelveSolea,
         "Ciclo de doce tiempos; perfil inicial por definir con variantes de toque.", "referencia"},
        {"buleria", "Bulerías", "solea", MeterKind::TwelveBeat, 12.0, eFlamencoMode(), twelveBuleria,
         "Ciclo de doce tiempos con flexibilidad de acentuación y fraseo.", "referencia"},
        {"alegrias", "Alegrías", "solea", MeterKind::TwelveBeat, 12.0, aFlamencoMode(), twelveSolea,
         "Cantiña de doce tiempos; perfil armónico y tonal configurable.", "referencia"},
        {"cantiñas", "Cantiñas", "solea", MeterKind::TwelveBeat, 12.0, aFlamencoMode(), twelveSolea,
         "Familia de cantiñas; comparte marco métrico con variantes propias.", "referencia"},
        {"tangos", "Tangos", "tangos", MeterKind::Binary, 4.0, eFlamencoMode(), fourBeatPositions(),
         "Compás binario/cuaternario de referencia.", "referencia"},
        {"tientos", "Tientos", "tangos", MeterKind::Binary, 4.0, eFlamencoMode(), fourBeatPositions(),
         "Compás binario pausado; requiere plantilla de fraseo específica.", "referencia"},
        {"farruca", "Farruca", "tangos", MeterKind::Binary, 4.0, eFlamencoMode(), fourBeatPositions(),
         "Perfil binario inicial; tonalidad y acentos configurables.", "referencia"},
        {"fandangos_huelva", "Fandangos de Huelva", "fandangos", MeterKind::Ternary, 3.0, aFlamencoMode(), threeBeatPositions(),
         "Compás ternario de referencia; admite estilos locales.", "referencia"},
        {"malaguena", "Malagueña", "fandangos", MeterKind::Free, 0.0, aFlamencoMode(), {},
         "Forma libre; no aplicar cuantización cíclica rígida.", "referencia"},
        {"seguiriya", "Seguiriya", "seguiriya", MeterKind::TwelveBeat, 12.0, eFlamencoMode(), twelveSeguiriya,
         "Ciclo de doce tiempos con agrupación y acentos propios.", "referencia"},
        {"taranta", "Taranta", "levante", MeterKind::Free, 0.0, eFlamencoMode(), {},
         "Forma libre; priorizar fraseo y afinación modal.", "referencia"},
        {"granaina", "Granaína", "levante", MeterKind::Free, 0.0, aFlamencoMode(), {},
         "Forma libre; evitar cuantización métrica automática.", "referencia"},
        {"rumba", "Rumba", "otros", MeterKind::Binary, 4.0, aFlamencoMode(), fourBeatPositions(),
         "Pulso binario; patrón inicial genérico, pendiente de variantes.", "referencia"},
        {"sevillanas", "Sevillanas", "otros", MeterKind::Ternary, 3.0, aFlamencoMode(), threeBeatPositions(),
         "Compás ternario de referencia.", "referencia"}
    };
}

std::span<const PaloFamily> PaloCatalog::families() const noexcept {
    return families_;
}

std::span<const PaloProfile> PaloCatalog::palos() const noexcept {
    return palos_;
}

const PaloProfile* PaloCatalog::find(std::string_view id) const noexcept {
    for (const auto& palo : palos_) {
        if (palo.id == id) return &palo;
    }
    return nullptr;
}

std::vector<const PaloProfile*> PaloCatalog::inFamily(std::string_view familyId) const {
    std::vector<const PaloProfile*> result;
    for (const auto& palo : palos_) {
        if (palo.familyId == familyId) result.push_back(&palo);
    }
    return result;
}

} // namespace flamenco
