#include "musicTrack.h"

MusicTrack::MusicTrack(const std::string& name, const std::string& path, const float volume)
{
	this->m_name = name;
	this->m_path = path;
	this->m_volume = volume;
}

const std::string MusicTrack::path() const
{
	return this->m_path;
}

const float MusicTrack::volume() const
{
	return this->m_volume;
}

void MusicTrack::setVolume(const float volume)
{
	this->m_volume = volume;
}
