// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once
#include <string>
#include <cstdint>
namespace BiostarBoardPolicy
{
inline bool VerifiedModel(const std::string& model) { return model == "A620MP-E PRO"; }
inline bool CandidateModel(const std::string& model)
{
    return model == "A620MH AURORA" || model == "B650MP-E PRO" ||
           model == "B650MXC PRO" || model == "B650MT-E PRO";
}
inline bool AllowedSubsystem(const std::string& model, unsigned vendor, unsigned device)
{
    return vendor == 0x1565 && (VerifiedModel(model) ? device == 0x370D :
           CandidateModel(model));
}
inline bool PlausibleState(uint8_t enable, uint8_t effect, uint8_t speed)
{
    return effect >= 0x81 && effect <= 0x89 && speed != 0 &&
           (enable & 0x3D) == 0;
}
}
