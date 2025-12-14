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

// TheSuperHackers @feature 2025 macOS port - OpenAL audio manager for macOS

#pragma once

#include "Common/AudioManager.h"

#ifdef __APPLE__
#include <OpenAL/al.h>
#include <OpenAL/alc.h>
#else
#include <AL/al.h>
#include <AL/alc.h>
#endif

/**
 * OpenAL-based audio manager for macOS.
 * Replaces the Windows-only Miles Sound System.
 */
class OpenALAudioManager : public AudioManager
{
public:
    OpenALAudioManager();
    virtual ~OpenALAudioManager();

    virtual void init() override;
    virtual void reset() override;
    virtual void update() override;
    
    virtual void setVolume(float volume) override;
    virtual float getVolume() const override;
    
    virtual void setListenerPosition(const Coord3D *position) override;
    virtual void setListenerOrientation(const Coord3D *forward, const Coord3D *up) override;
    
    virtual AudioEventRTS* playAudioEvent(const AsciiString &eventName) override;
    virtual AudioEventRTS* playAudioEventGlobal(const AsciiString &eventName) override;
    
    virtual void stopAllAudio() override;
    virtual void pauseAudio() override;
    virtual void resumeAudio() override;

protected:
    ALCdevice* m_device;
    ALCcontext* m_context;
    float m_volume;
    bool m_initialized;
};
