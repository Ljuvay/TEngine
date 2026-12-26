#ifndef TEXTURE_H
#define TEXTURE_H

#include <stb_image.h>

#include <string>
#include <iostream>
#include <vector>

#include "common.h"

struct Texture
{
	GLuint tex = 0;

	Texture() = default;
	~Texture() { destroy(); };

	Texture(const Texture&) = delete;
	Texture& operator=(const Texture&) = delete;

	Texture(Texture&& o) noexcept : tex(o.tex) { o.tex = 0; }
	Texture& operator=(Texture&& o) noexcept
	{
		if (this != &o) {
			destroy();
			tex = o.tex; o.tex = 0;
		}
		return *this;
	}

	void upload(const std::string& path)
	{
		destroy();

		int x{}, y{}, z{};
		int force_channels{ 4 };
		unsigned char* image_data = stbi_load(path.c_str(), &x, &y, &z, force_channels);
		if (!image_data)
		{
			std::cerr << "[TEXTURE] Could not load " << path << std::endl;
			return;
		}
		
		int byteWidth = x * 4;
		unsigned char* top = NULL;
		unsigned char* bottom = NULL;
		unsigned char temp{ 0 };
		int half_height = y / 2;

		for (int row{ 0 }; row < half_height; row++)
		{
			top = image_data + row * byteWidth;
			bottom = image_data + (y - row - 1) * byteWidth;
			for (int col{ 0 }; col < byteWidth; col++)
			{
				temp = *top;
				*top = *bottom;
				*bottom = temp;
				top++;
				bottom++;
			}
		}
		glGenTextures(1, &tex);
		glBindTexture(GL_TEXTURE_2D, tex);
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, x, y, 0, GL_RGBA, GL_UNSIGNED_BYTE, image_data);
		glGenerateMipmap(GL_TEXTURE_2D);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
		GLfloat max_aniso = 0.0f;
		if (max_aniso > 0.0f) {
			glGetFloatv(GL_MAX_TEXTURE_MAX_ANISOTROPY, &max_aniso);
			glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MAX_ANISOTROPY, max_aniso);
		}
		stbi_image_free(image_data);
		return;
	}

	void uploadFloatData(int width, int height, const std::vector<float>& data)
	{
		destroy();
		if (data.size() != static_cast<size_t>(width * height))
		{
			std::cerr << "[TEXTURE] Invalid float texture data size\n";
			return;
		}

		glGenTextures(1, &tex);
		glBindTexture(GL_TEXTURE_2D, tex);

		glTexImage2D(GL_TEXTURE_2D, 0, GL_R32F, width, height, 0, GL_RED, GL_FLOAT, data.data());

		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

		glBindTexture(GL_TEXTURE_2D, 0);
	}

	void destroy()
	{
		if (tex) { glDeleteTextures(1, &tex); }
		tex = 0;
	}
};

#endif // !TEXTURE_H
