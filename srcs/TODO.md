+ mark virtual func as final
+ handle time
+ add generic drawable shape
+ add unit test for each modules
+ code quality with SONAR
+ clean and format the code
+ contain = in shape + in clip
+ add canva

### Layout
modify stack layout to flex layout, add wrap and more
allow to add child to layout and don't apply on all children of parent
(`addChild()`)

### Keyboard

+ fix key for kb layout
+ fix keyboard focus to allow focus on Tab or mouse focus and stop iterate over all views

### global

+ replace all default type by std::(u)intXX_t or std::size_t

### log

+ make log thread safe by replace counter by atomic

### docs

+ create a good documentation with example

- event.cppm
- keyboard.cppm
- keyboardview.cppm
- mouse.cppm
- mouseview.cppm
- shader.cppm
- uniform.cppm
- rectangle.cppm
- text.cppm
- view.cppm
- context.cppm
- renderer.cppm
- sanitize.cppm
- text_rasterizer.cppm
- window.cppm

