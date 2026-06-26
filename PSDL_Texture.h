#include <string>
#include <iostream>
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#pragma once

class PSDL_Texture
{
private:
    static const int maxMovementOffset = 20; // used as a boundry for the talking animations
    int originalPosition;
    int destination;
    bool moveUp = false;
    bool moveDown = false;
    SDL_Texture *texture;
    SDL_Renderer *renderer;
    SDL_Rect rect;

public:
    PSDL_Texture(std::string pathToPhoto, SDL_Renderer *renderer, int xPosition, int yPosition, double width, double hight)
    {
        SDL_Surface *surface = IMG_Load(pathToPhoto.c_str());
        if (!surface)
        {
            std::cout << "Could not create texture " << pathToPhoto << std::endl;
        }
        this->texture = SDL_CreateTextureFromSurface(renderer, surface);
        this->renderer = renderer;
        SDL_FreeSurface(surface);
        rect.x = xPosition;
        rect.y = yPosition;
        rect.h = hight;
        rect.w = width;
        originalPosition = yPosition;
        destination = yPosition + maxMovementOffset;
    }
    ~PSDL_Texture()
    {
        SDL_DestroyTexture(this->texture);
    }

    void render()
    {
        SDL_RenderCopy(renderer, texture, nullptr, &rect);
    }

    SDL_Texture *getTexture()
    {
        return this->texture;
    }

    SDL_Rect *getRect()
    {
        return &rect;
    }

    int getXPosition()
    {
        return rect.x;
    }
    void setXPosition(int xPosition)
    {
        rect.x = xPosition;
    }

    int getYPosition()
    {
        return rect.y;
    }
    void setYPosition(int yPosition)
    {
        rect.y = yPosition;
    }

    int getWidth()
    {
        return rect.w;
    }
    void setWidth(int width)
    {
        rect.w = width;
    }

    int getHight()
    {
        return rect.h;
    }
    void setHight(int hight)
    {
        rect.h = hight;
    }

    // Animation functions, can be moved to another class later.
    void talkingAnimation(bool shouldTalk)
    {
        if (shouldTalk)
        {
            if (rect.y == originalPosition || rect.y < originalPosition)
            {
                moveDown = true;
                moveUp = false;
            }
            else if (rect.y == destination || rect.y > destination)
            {
                moveDown = false;
                moveUp = true;
            }
            if (moveDown)
            {
                rect.y++;
            }
            if (moveUp)
            {
                rect.y--;
            }
        }
    }
};