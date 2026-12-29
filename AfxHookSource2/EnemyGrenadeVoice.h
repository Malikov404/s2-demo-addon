/*
 * SPDX-License-Identifier: AGPL-3.0-only
 * MyoNZ111 and WangChuDi, WangChuDi/advancedfx (3ab20db4, 690900da).
 */

#pragma once
#include <cstring>
#include "MirvPovAgentVoiceData.h"

namespace EnemyGrenadeVoice {
struct CueMatch {
    int team = 0;
    int slot = -1;
};

inline CueMatch MatchCue(const char * cue)
{
    if(!cue) return {};
    const char * dot = strchr(cue, '.');
    if(!dot) return {};
    for(const auto & voice : MirvPovAgentVoice::kThrows) {
        size_t length = strlen(voice.family);
        if(length != static_cast<size_t>(dot - cue) || _strnicmp(voice.family, cue, length)) continue;
        for(size_t column = 0; column < std::size(voice.stems); ++column) {
            for(auto stem : voice.stems[column]) {
                if(!stem) break;
                if(!_stricmp(dot + 1, stem)) return {voice.team, MirvPovAgentVoice::kThrowSlots[column]};
            }
        }
        return {};
    }
    return {};
}

inline bool OpposingTeam(int team, int povTeam)
{
    return (team == 2 && povTeam == 3) || (team == 3 && povTeam == 2);
}
}
