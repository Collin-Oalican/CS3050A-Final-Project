# How to use the UI system

```cpp

// This struct contains the attributes of widgets,
// not all widgets use every field of the struct.
Widget::CreateInfo rootPaneInfo {
    .name = "root",                           // display name for debugging purposes
    .anchor = Widget::LayoutOrigin::TOP_LEFT, // where it's position is relative to from the parent
    .pivot = Widget::LayoutOrigin::TOP_LEFT,  // where this widget's origin is relative to itself
    .position{ 0, 0 },                        // position relative to its anchor point on the parent
    .size{ 640, 480 },                        // size in pixels
    .bgColor{ 1.0, 0.0, 0.0 },
    .cornerRounding = 0.0f
};

// use the create function for the type of widget you are making,
// and pass in the info struct along with anything else it needs
auto rootPane = Pane::Create(rootPaneInfo);

// GUI requires one widget to be the root (this one covers
// the whole screen as the background)
gui = std::make_unique<Gui>(*renderer, rootPane);

// Add more widgets as children of the root:

// Buttons need a function that activates when you press it,
// this can be a lambda, a free function, a class with a call operator etc...
auto testPress = [](Button& b) {
    std::cout << "pressed the left button\n";
    b.SetColor({ 0.0, 0.0, 0.0 });
};

Widget::CreateInfo leftButtonInfo {
    .name = "left",
    .anchor = Widget::LayoutOrigin::MIDDLE_LEFT,
    .pivot = Widget::LayoutOrigin::MIDDLE_LEFT,
    .position{ 50, 0 },
    .size{ 200, 150 },
    .bgColor{ 1.0, 1.0, 1.0 },
    .cornerRounding = 0.2f
};

// Button requires a press function as well as creation info
auto leftButton = Button::Create(leftButtonInfo, testPress);

// add it as a child to the root widget
rootPane->AddChild(leftButton);

// ...

// example of using a struct which contains state and a call operator
// to toggle a color on and off. you could do the same thing with a free function
struct StatefulAction
{
    bool enabled = false;
    void operator()(Button& button)
    {
        button.SetColor(enabled ? glm::vec3{ 1.0, 1.0, 1.0 } : glm::vec3{} );
        enabled = !enabled;
    }
};

auto nestedButton = Button::Create(nestedButtonInfo, StatefulAction{});
rightPane->AddChild(nestedButton);
```
