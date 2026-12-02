#include "Animation.h"
#include <windows.h>

Animation* Animation::create()
{
    return new Animation;
}

void Animation::addImage(const char* filename)
{
	if (!filename || GetFileAttributesA(filename) == INVALID_FILE_ATTRIBUTES)
		return;

	IMAGE img;
	loadimage(&img, filename);
	if (img.getwidth() <= 0 || img.getheight() <= 0)
		return;

	m_ImageArray.push_back(img);
}

IMAGE* Animation::index(size_t i)
{
	if (m_ImageArray.empty())
		return nullptr;
	if (i >= m_ImageArray.size())
		i = 0;
	return &m_ImageArray[i];
}

