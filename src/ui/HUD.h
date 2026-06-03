#ifndef HUD_H
#define HUD_H

class HUD {
private:
    int screenWidth;
    int screenHeight;

public:
    HUD();
    ~HUD();

    void resize(int w, int h);
    void draw(int score, int totalGems, float timeLeft);
};

#endif // HUD_H
