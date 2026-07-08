#include <string>
#include <iostream>
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>
#include "PSDL_Window.h"
#pragma once

enum TextSize
{
    SMALL,
    MIDDLE,
    LARGE,
};

class PSDL_Text
{
private:
    SDL_Texture *texture;
    SDL_Renderer *renderer;
    SDL_Rect rect;
    PSDL_WINDOW *window;
    Uint8 transparancyLevel = 0;
    bool shouldSetTransparancyFlag = false;
    const double hightForSmallFont = 2;
    const double hightForMiddleFont = 4;
    const double hightForLargeFont = 10;
    const double widthPerSmallCharater = 0.5;
    const double widthPerMiddleCharater = 1;
    const double widthPerLargerCharater = 2;

    void calculateSize(TextSize textSize, std::string textToBeDrawn, SDL_Rect *rect)
    {
        int windowWidth, windowHight;
        SDL_GetWindowSize(this->window->getWindowHandle(), &windowWidth, &windowHight);

        double textWidth;
        double textHight;
        switch (textSize)
        {
        case LARGE:
            textWidth = textToBeDrawn.size() * widthPerLargerCharater;
            textHight = hightForLargeFont;
            break;
        case MIDDLE:
            textWidth = textToBeDrawn.size() * widthPerMiddleCharater;
            textHight = hightForMiddleFont;
            break;
        case SMALL:
            textWidth = textToBeDrawn.size() * widthPerSmallCharater;
            textHight = hightForSmallFont;
            break;
        }

        rect->w = textWidth * (windowWidth / 100);
        rect->h = textHight * (windowHight / 100);
    }

    void calculatePosition(double unitsForX, double unitsFroY, SDL_Rect *rect)
    {
        int windowWidth, windowHight;
        SDL_GetWindowSize(this->window->getWindowHandle(), &windowWidth, &windowHight);
        rect->x = unitsForX * windowWidth / 100;
        rect->y = unitsFroY * windowHight / 100;
    }

public:
    PSDL_Text(std::string textToDraw, TTF_Font *font, SDL_Color color, SDL_Renderer *renderer, double xPosition, double yPosition, TextSize textSize, PSDL_WINDOW *window)
    {
        SDL_Surface *surface = TTF_RenderText_Blended(font, textToDraw.c_str(), color);
        if (!surface)
        {
            std::cout << "Could not render text " << textToDraw << std::endl;
        }
        this->texture = SDL_CreateTextureFromSurface(renderer, surface);
        this->renderer = renderer;
        SDL_FreeSurface(surface);
        this->window = window;
        calculateSize(textSize, textToDraw, &rect);
        calculatePosition(xPosition, yPosition, &rect);

        SDL_SetTextureBlendMode(this->texture, SDL_BLENDMODE_BLEND);
    }
    ~PSDL_Text()
    {
        SDL_DestroyTexture(this->texture);
    }

    void fadeIn(Uint8 *maxTransparansyLevel)
    {
        if (transparancyLevel < *maxTransparansyLevel)
        {
            transparancyLevel += 1.5;
            SDL_SetTextureAlphaMod(this->texture, (Uint8)transparancyLevel);
        }
    }

    void renderFadeIn(Uint8 maxTransparansyLevel)
    {
        fadeIn(&maxTransparansyLevel);
        SDL_RenderCopy(renderer, texture, nullptr, &rect);
    }

    void render(Uint8 transparansyLevel)
    {
        SDL_SetTextureAlphaMod(this->texture, transparansyLevel);
        SDL_RenderCopy(renderer, texture, nullptr, &rect);
    }

    void render()
    {
        SDL_RenderCopy(renderer, texture, nullptr, &rect);
    }

    void setTransparancyLeve(Uint8 transparancyLevel)
    {
        SDL_SetTextureAlphaMod(this->texture, transparancyLevel);
    }

    int getXPosition()
    {
        return this->rect.x;
    }
    void setXPosition(double xPosition)
    {
        this->rect.x = xPosition;
    }

    int getYPosition()
    {
        return this->rect.y;
    }
    void setYPosition(double yPosition)
    {
        this->rect.y = yPosition;
    }

    int getWidth()
    {
        return this->rect.w;
    }
    void setWidth(double width)
    {
        this->rect.w = width;
    }

    int getHight()
    {
        return this->rect.h;
    }
    void setHight(double hight)
    {
        this->rect.h = hight;
    }

    bool getShouldSetTransparancyFlag()
    {
        return shouldSetTransparancyFlag;
    }

    void setShouldSetTransparancyFlag(bool shouldSetTransparancyFlag)
    {
        this->shouldSetTransparancyFlag = shouldSetTransparancyFlag;
    }
};