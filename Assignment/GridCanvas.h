#ifndef GridCanvas_h
#define GridCanvas_h
#include "Canvas.h"
#include "CircleAlgorithms.h"

struct Color { GLubyte red, green, blue; };
namespace Colors
{
    const Color Gray = { 160, 160, 160 };
    const Color Blue = { 0, 90, 255 };
    const Color Red = { 220, 30, 30 };
}
const GLfloat ThinLine = 1.0f;
const GLfloat ThickLine = 4.0f;

//! Behaviour shared by both programs: draws the grid and circles, handles ESC.
class GridCanvas : public Canvas
{
public:
    void display() override;
    void onKeyboard(unsigned char key, int x, int y) override;
protected:
    GridCanvas();
    //! Draw whatever the derived program shows on top of the grid.
    virtual void drawOverlay() = 0;
    //! Handle keys other than ESC.
    virtual void onKey(unsigned char /*key*/) {}
    void drawGridCircle(const Circle& circle, const Color& color, GLfloat lineWidth);
    //! The grid laid out for the current window size.
    const Grid& laidOutGrid();
    Grid _grid;
};

//! Create the canvas and run the event loop.
void runCanvas(int argc, char** argv, GridCanvas* (*makeCanvas)(), const char* title);
#endif
