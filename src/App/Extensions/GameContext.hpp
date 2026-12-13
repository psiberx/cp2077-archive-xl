#pragma once

#include "Core/Runtime/HostImage.hpp"

namespace App
{
class GameContext
{
public:
    GameContext(const Core::SemVer& aProductVer)
        : m_gameVersion(static_cast<uint8_t>(aProductVer.major),
                        static_cast<uint8_t>(aProductVer.minor),
                        static_cast<uint8_t>(aProductVer.patch))
        , m_isEP1(Red::CGameEngine::Get()->isEP1)
    {
    }

    [[nodiscard]] bool CheckGameVersion(const std::string& aCondition) const
    {
        return semver::range::satisfies(m_gameVersion, aCondition);
    }

    [[nodiscard]] bool CheckInstalledDLC(const std::string& aCondition) const
    {
        if (aCondition == "ep1") {
            return m_isEP1;
        }

        if (aCondition == "none") {
            return !m_isEP1;
        }

        return aCondition.empty();
    }

private:
    semver::version m_gameVersion;
    bool m_isEP1;
};
}
