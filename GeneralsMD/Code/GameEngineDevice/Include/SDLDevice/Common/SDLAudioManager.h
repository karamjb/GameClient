/*
**	Command & Conquer Generals Zero Hour(tm)
**	Copyright 2025 TheSuperHackers
**
**	This program is free software: you can redistribute it and/or modify
**	it under the terms of the GNU General Public License as published by
**	the Free Software Foundation, either version 3 of the License, or
**	(at your option) any later version.
**
**	This program is distributed in the hope that it will be useful,
**	but WITHOUT ANY WARRANTY; without even the implied warranty of
**	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
**	GNU General Public License for more details.
**
**	You should have received a copy of the GNU General Public License
**	along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/

////////////////////////////////////////////////////////////////////////////////
//  SDL/OpenAL-based audio manager for macOS and Linux platforms              //
////////////////////////////////////////////////////////////////////////////////

#pragma once

#include "Common/GameAudio.h"

//-------------------------------------------------------------------------------------------------
/** SDL/OpenAL-based audio manager implementation */
//-------------------------------------------------------------------------------------------------
class SDLAudioManager : public AudioManager
{
public:
    SDLAudioManager();
    virtual ~SDLAudioManager();

    virtual void init(void);
    virtual void reset(void);
    virtual void update(void);

    // Audio control
    virtual void setVolume(Real volume, AudioAffect affect);
    virtual Real getVolume(AudioAffect affect) const;
    virtual void stopAllAudio(void);
    virtual void pauseAllAudio(void);
    virtual void resumeAllAudio(void);

    // Focus handling
    virtual void loseFocus(void);
    virtual void regainFocus(void);

    // Sound playback
    virtual AudioHandle playAudioEvent(AudioEventRTS* event);
    virtual void stopAudioEvent(AudioHandle handle);
    virtual Bool isAudioEventPlaying(AudioHandle handle) const;

    // 3D audio positioning
    virtual void setListenerPosition(const Coord3D* position, const Coord3D* orientation);

    // Music
    virtual void playMusic(const AsciiString& trackName);
    virtual void stopMusic(void);

private:
    bool m_initialized;
    bool m_hasFocus;
    Real m_masterVolume;
    Real m_musicVolume;
    Real m_sfxVolume;
    Real m_voiceVolume;
};
