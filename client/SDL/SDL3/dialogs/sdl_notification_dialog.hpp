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

#pragma once

#include <string>
#include <vector>

#include <SDL3/SDL.h>

#include "sdl_widget.hpp"
#include "sdl_widget_list.hpp"

/** A window showing a message that needs no answer.
 *
 * Unlike a message box it does not wait: the main loop keeps drawing the session while it is
 * shown, and the caller closes it when the message no longer applies.
 * All methods must be called on the SDL main thread.
 */
class SdlNotificationDialog : public SdlWidgetList
{
  public:
	SdlNotificationDialog() = default;
	~SdlNotificationDialog() override;

	SdlNotificationDialog(const SdlNotificationDialog& other) = delete;
	SdlNotificationDialog(SdlNotificationDialog&& other) = delete;
	SdlNotificationDialog& operator=(const SdlNotificationDialog& other) = delete;
	SdlNotificationDialog& operator=(SdlNotificationDialog&& other) = delete;

	/** Shows the window, or replaces the message of the one already shown. */
	[[nodiscard]] bool show(const std::string& title, const std::string& message,
	                        SDL_Window* parent);
	void hide();

	/** Returns true if the event was meant for the notification window. */
	[[nodiscard]] bool handleEvent(const SDL_Event& event);

  protected:
	[[nodiscard]] bool updateInternal() override;

  private:
	std::string _message;
	std::vector<SdlWidget> _text;
};
