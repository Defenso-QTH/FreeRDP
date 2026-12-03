/**
 * FreeRDP: A Remote Desktop Protocol Implementation
 * SDL Client notification window
 *
 * Copyright 2026 Quentin Thébault <quentin.thebault@defenso.fr>
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include <tuple>

#include "sdl_notification_dialog.hpp"

static const size_t window_width = 400;
/* Height of one line of text: the text is scaled to it, keeping its aspect ratio. */
static const size_t line_height = 40;
static const float padding = 10.0f;
static const size_t window_height = line_height + 2 * static_cast<size_t>(padding);

SdlNotificationDialog::~SdlNotificationDialog()
{
	hide();
}

bool SdlNotificationDialog::show(const std::string& title, const std::string& message,
                                 SDL_Window* parent)
{
	_message = message;

	if (!_window)
	{
		if (!reset(title, window_width, window_height))
		{
			hide();
			return false;
		}

		/* Lets the window manager place it over the session window. */
		if (parent && !SDL_SetWindowParent(_window.get(), parent))
			SDL_LogWarn(SDL_LOG_CATEGORY_APPLICATION, "[%s] SDL_SetWindowParent failed with %s",
			            __func__, SDL_GetError());

		/* Not wrapped: the wrapped rendering does not keep the aspect ratio of the text. */
		const SDL_FRect rect = { padding, padding, window_width - 2.0f * padding, line_height };
		_text.emplace_back(_renderer, rect);
	}
	else if (!SDL_SetWindowTitle(_window.get(), title.c_str()))
		SDL_LogWarn(SDL_LOG_CATEGORY_APPLICATION, "[%s] SDL_SetWindowTitle failed with %s",
		            __func__, SDL_GetError());

	return update();
}

void SdlNotificationDialog::hide()
{
	_buttons.clear();
	_text.clear();
	_renderer = nullptr;
	_window = nullptr;
	_message.clear();
}

bool SdlNotificationDialog::handleEvent(const SDL_Event& event)
{
	if (!_window)
		return false;

	auto window = SDL_GetWindowFromEvent(&event);
	if (window != _window.get())
		return false;

	switch (event.type)
	{
		case SDL_EVENT_WINDOW_CLOSE_REQUESTED:
			/* Closing it only dismisses the message, the session goes on. */
			hide();
			break;
		case SDL_EVENT_WINDOW_SHOWN:
		case SDL_EVENT_WINDOW_EXPOSED:
		case SDL_EVENT_WINDOW_RESIZED:
		case SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED:
			std::ignore = update();
			break;
		default:
			break;
	}
	return true;
}

bool SdlNotificationDialog::updateInternal()
{
	for (auto& text : _text)
	{
		if (!text.update_text(_message))
			return false;
	}
	return true;
}
