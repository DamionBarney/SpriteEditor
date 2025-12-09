# Sprite Editor

This project is a fully functional 2D sprite editor built using C++ and Qt Widgets.  
It allows users to create pixel art, animate it through multiple frames, preview animations at adjustable FPS, and save/load their work via a custom JSON format.

The editor was designed as an educational project to practice GUI programming, custom widget behavior, file serialization, and state management in Qt.

---

## Features

### Drawing and Editing
- Pixel-by-pixel drawing on a customizable-size canvas  
- Full RGB/HSV color picker  
- Basic colors and custom color palette  
- Fill Bucket tool (flood fill)  
- Replace Color tool for rapid palette adjustments  
- Onion Skinning to assist with frame-to-frame animation  

### Animation Tools
- Add and remove frames  
- Scrollable frame list  
- Live preview window  
- Adjustable FPS slider  
- Onion skin overlay showing adjacent frames  

### Saving and Loading
- Save project as JSON (frames, canvas size, pixel data, colors, FPS, etc.)  
- Load previously saved sprite projects  
- Consistent and safe serialization for multi-frame animations  

### User Interface
- Clean, dark-themed interface  
- Large workspace canvas with transparency grid  
- Organized tool panels  
- Zoom controls  
- Canvas size adjustment pane  
- Custom Qt signals/slots for interactive UI behavior  

---

## Technologies Used
- C++17  
- Qt Widgets / Qt5  
- QPainter, QImage, QColor, QJsonDocument  
- Model/View architecture concepts  
- Custom UI components and event handling
