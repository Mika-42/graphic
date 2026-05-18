#include <glm/glm.hpp>
#include <glm/gtc/constants.hpp>
#include <glm/gtc/random.hpp>
#include <iostream>
#include <memory>
#include <string>

import mka.graphic.window;
import mka.graphic.opengl.renderer;
import mka.graphic.view;

import mka.graphic.layout.stack;
import mka.graphic.layout.grid;
import mka.graphic.layout.anchor;
import mka.graphic.layout.scroll;

import mka.graphic.sanitize;
import mka.graphic.event;
import mka.graphic.log;

using namespace mka::graphic;

enum class KeyColor { Black, White };
enum class KeyNote { C, D, E, F, G, A, B };
enum class KeySymbol { Sharp, Bemol, None };
/*
class PianoOctave : public View {
    public:
  glm::vec4 whiteKeyColor;
  glm::vec4 blackKeyColor;
  int octave = 0;

  struct KeyInfo {
    KeyNote note;
    KeySymbol symbol;
    KeyColor color;
    const float height;
    const float position;
  };

  const KeyInfo keyPattern[12] = {
      KeyInfo{KeyNote::C, KeySymbol::None, KeyColor::White, 1.5f, 0.0f},  // C
      KeyInfo{KeyNote::D, KeySymbol::None, KeyColor::White, 1.5f, 1.5f},  // D
      KeyInfo{KeyNote::E, KeySymbol::None, KeyColor::White, 1.5f, 3.0f},  // E
      KeyInfo{KeyNote::F, KeySymbol::None, KeyColor::White, 1.5f, 4.5f},  // F
      KeyInfo{KeyNote::G, KeySymbol::None, KeyColor::White, 1.5f, 6.0f},  // G
      KeyInfo{KeyNote::A, KeySymbol::None, KeyColor::White, 1.5f, 7.5f},  // A
      KeyInfo{KeyNote::B, KeySymbol::None, KeyColor::White, 1.5f, 9.0f},  // B
      KeyInfo{KeyNote::C, KeySymbol::Sharp, KeyColor::Black, 1.0f, 1.0f}, // C#
      KeyInfo{KeyNote::D, KeySymbol::Sharp, KeyColor::Black, 1.0f, 2.5f}, // D#
      KeyInfo{KeyNote::F, KeySymbol::Sharp, KeyColor::Black, 1.0f, 5.5f}, // F#
      KeyInfo{KeyNote::G, KeySymbol::Sharp, KeyColor::Black, 1.0f, 7.0f}, // G#
      KeyInfo{KeyNote::A, KeySymbol::Sharp, KeyColor::Black, 1.0f, 8.5f}  // A#
  };

  void draw(Renderer &renderer) override {

    const float keyHeight = geometry.w / 10.5f;
    const float radius = keyHeight * 0.25f;

    for (auto &k : keyPattern) {
      const bool isBlackKey = (k.color == KeyColor::Black);
      const glm::vec4 keyColor = isBlackKey ? blackKeyColor : whiteKeyColor;
      const float keyWidth = geometry.z * (isBlackKey ? 0.6f : 1.0f);

      Rectangle key{
          .geometry = {geometry.x, 0.0f, keyWidth, k.height * keyHeight},
          .radius = {radius, radius, 0, 0},
          .backgroundColorA = keyColor,
          .backgroundColorB = keyColor,
      };

      key.geometry.y =
          geometry.y + geometry.w - (k.position + k.height) * keyHeight;

      renderer.add(key);
    }
  }
};
*/

class A : public View {
public:
    A() = default;
    A(glm::vec4 c) : cc(c) {
        aa.backgroundColorA = cc;
        aa.backgroundColorB = cc;
    }

    void draw(Renderer &renderer) override {

        aa.geometry.x = getPosition(PositionType::Absolute).x;
        aa.geometry.y = getPosition(PositionType::Absolute).y;
        aa.geometry.z = getPrefferedSize().x;
        aa.geometry.w = getPrefferedSize().y;
       // aa.radius = glm::vec4(90.0f);

        aa.borderColor = glm::vec4(1.0f);
       // aa.shadowColor = {0.5f, 0.25f, 1.0f, 0.5f};
        //aa.shadowOffset = {10.0f, 10.0f};
        aa.params = {60.0f, 50.0f, 10.0f, 5.0f};
        aa.flags.z = getClipIndex();
        renderer.add(aa);
    }

    bool contain(const MouseEventView &mouse) override {
        return (distance(aa, mouse.position()) <= mouse.cursorRadius());
    }

    void onEnter(const MouseEventView &) {
        aa.backgroundColorA = aa.backgroundColorB = glm::vec4(1.0f, 0.0f, 0.5f, 1.0f);
    }

    void onLeave(const MouseEventView &) { aa.backgroundColorA = aa.backgroundColorB = cc; }


	Event<> APressed;
	Event<> ZPressed;
    void onKeyboardEvent(const KeyboardEventView &kb) override {

        if (kb.isPressed(Key::A)) {
			APressed.send();
		}

        if (kb.isPressed(Key::Z)) {
			ZPressed.send();
        }
    }

private:
    glm::vec4 cc;
    Rectangle aa;
};

int main() {
    auto ctx = mka::graphic::createContext(mka::graphic::API::OpenGL, mka::graphic::Loader::Glad);
    Window app(1200, 800, "ClipView Nesting Test", std::move(ctx));

    // 🟦 ROOT FloatView - Conteneur flottant principal
    auto root = std::make_shared<A>(glm::vec4{0.0f});

    auto rectA = std::make_shared<A>(glm::vec4{1.0f, 0.0f, 0.0f, 0.75f}); // Rouge
    auto rectB = std::make_shared<A>(glm::vec4{0.0f, 1.0f, 0.0f, 0.75f}); // Rouge
    auto rectC = std::make_shared<A>(glm::vec4{0.0f, 0.0f, 1.0f, 0.75f}); // Rouge
    //auto rectD = std::make_shared<A>(glm::vec4{1.0f, 0.0f, 1.0f, 1.0f}); // Rouge

    rectA->setPreferredSize(glm::vec2{100.0f});
    rectB->setPreferredSize(glm::vec2{100.0f});
    rectC->setPreferredSize(glm::vec2{100.0f});
   // rectD->setPreferredSize(glm::vec2{70.0f});

	rectB->setPosition({10.0f, 30.0f});
    //rectA->setSizeMode(View::SizeMode::Fill);
    rectB->setSizeMode(View::SizeMode::Fill);
    rectC->setSizeMode(View::SizeMode::Fill);

    auto s = std::make_shared<ScrollLayout>(root.get());
	s->addChild(rectA);
	s->addChild(rectB);
//	s->setMinScrollY(0.0f);
//	s->setMaxScrollY(100.0f);

	int counter = 0.0f;
	root->setKeyboardFocus(true);

    auto l1 = event::link(*root.get(), &A::APressed, [&]{ 
			counter++; 
			s->setScrollY((float)counter);
			s->setScrollX((float)counter);
	});  
    auto l2 = event::link(*root.get(), &A::ZPressed, [&]{ 
			counter--;   
			s->setScrollY((float)counter); 
			s->setScrollX((float)counter); 
	});
	//s->right(rectA);
//    s->setDirection(StackLayout::Direction::Vertical).setAlign(StackLayout::Align::End).setGap(12.0f).reverse(true);
	/*s->setColumns({
			GridLayout::px(200.0f), 
			GridLayout::fr(1.0f), 
			GridLayout::fr(1.0f), 
	})
	.setRows({
			GridLayout::fr(1.0f),
			GridLayout::fr(1.0f),
			GridLayout::fr(1.0f),
	})
	.setGap(0.0f);
*/
    root->setLayout(s);
    root->addChild(rectA);
    root->addChild(rectB);
   // root->addChild(rectC);
  //  root->addChild(rectD);

//	s->placeChild(rectA, 0, 0, 2, 1, GridLayout::Align::End, GridLayout::Align::Start);  // Centré
//	s->placeChild(rectB, 0, 1, 1, 1, GridLayout::Align::Center, GridLayout::Align::Start);     // Remplit + Start
//	s->placeChild(rectC, 0, 2, 3, 1, GridLayout::Align::Start, GridLayout::Align::Start);         // Span complet + End

    /*
    // 🔴 CLIP 1 - ClipView principal (grand cercle rouge)
    auto el = std::make_shared<View>();
    el->setPosition({50.0f, 50.0f});
    el->setPreferredSize({400.0f, 400.0f});
    el->setRadius({200.0f, 200.0f, 200.0f, 200.0f});
    el->setClip(true);

    // 🟨 CLIP 2 - ClipView imbriqué (carré jaune avec coins arrondis)
    auto clip2 = std::make_shared<View>();
    clip2->setPosition({100.0f, 100.0f});
    clip2->setSizeMode(View::SizeMode::Fixed);
    clip2->setPreferredSize({250.0f, 250.0f});
    clip2->setRadius(glm::vec4{20.0f, 50.0f, 100.0f, 0.0f});
    clip2->setClip(true);

    // 🟢 CLIP 3 - ClipView le plus imbriqué (petit cercle vert)
    auto clip3 = std::make_shared<View>();
    clip3->setPosition({80.0f, 80.0f});
    clip3->setPreferredSize({120.0f, 120.0f});
    clip3->setClip(true);

    // Contenu TEST 1 - Rectangle A (doit être COMPLETEMENT coupé par clip3)
    auto rectA = std::make_shared<A>(glm::vec4{1.0f, 0.0f, 0.0f, 1.0f}); // Rouge
    rectA->setPosition({-20.0f, -20.0f});
    rectA->setPreferredSize({80.0f, 80.0f});

    // Contenu TEST 2 - Rectangle B (partiellement visible dans clip3)
    auto rectB = std::make_shared<A>(glm::vec4{0.0f, 1.0f, 0.0f, 1.0f}); // Vert
    rectB->setPosition({20.0f, 20.0f});
    rectB->setPreferredSize({100.0f, 100.0f});

    // Contenu TEST 3 - Rectangle C (visible dans clip2 mais pas clip3)
    auto rectC = std::make_shared<A>(glm::vec4{0.0f, 0.0f, 1.0f, 1.0f}); // Bleu
    rectC->setPosition({100.0f, 50.0f});
    rectC->setPreferredSize({120.0f, 80.0f});

    // Contenu TEST 4 - Rectangle D (visible dans clip1 mais pas clip2)
    auto rectD = std::make_shared<A>(glm::vec4{1.0f, 1.0f, 0.0f, 1.0f}); // Jaune
    rectD->setPosition({-50.0f, 150.0f});
    rectD->setPreferredSize({150.0f, 100.0f});
    rectD->setKeyboardFocus(true);

    // Contenu TEST 5 - Rectangle E (visible partout - référence)
    auto rectE = std::make_shared<A>(glm::vec4{1.0f, 0.0f, 1.0f, 1.0f}); // Magenta
    rectE->setPosition({0.0f, 0.0f});
    rectE->setPreferredSize({80.0f, 80.0f});

    // 🔧 ASSEMBLAGE IMBRIQUÉ (ORDRE IMPORTANT)
    // clip3 contient A et B
    clip3->addChild(rectA);
    clip3->addChild(rectB);

   // clip2 contient clip3 et C
    clip2->addChild(clip3);
    clip2->addChild(rectC);

  //  clip1 contient clip2 et D
    el->addChild(clip2);
    el->addChild(rectD);

    // root contient clip1 et E
    root->addChild(el);
    root->addChild(rectE);

    auto l1 = event::link(*rectE.get(), &View::MouseEnter, *rectD.get(), &A::onEnter);
    auto l2 = event::link(*rectE.get(), &View::MouseEnter, [&](const MouseEventView&){ Log::debug("Hi !"); });
    auto l3 = event::link(*rectE.get(), &View::MouseLeave, *rectD.get(), &A::onLeave);
  */
    /*
      HIERARCHIE FINALE:

    RealRoot
    │
    FloatView (root)
    ├── ClipView1 🔴 (grand cercle 400x400)
    │   ├── ClipView2 🟨 (carré 250x250)
    │   │   ├── ClipView3 🟢 (petit cercle 120x120)
    │   │   │   ├── Rect A 🔴 (COMPLÈTEMENT coupé)
    │   │   │   └── Rect B 🟢 (partiellement visible)
    │   │   └── Rect C 🔵 (visible dans clip2)
    │   └── Rect D 🟡 (visible dans clip1)
    └── Rect E 🟣 (visible partout)

  ----------------------------------------------------------
      [0] Root (no_clip)
       └── [1] Float (no_clip)
            ├── [2] Node (no_clip)
            └── [3] Clip 1 (no_clip)
                 ├── [5] D (clip = 3)
                 └── [4] Clip 2 (clip = 3)
                      ├── [6] C (clip = 4)
                      └── [6] Clip 3 (clip = 4)
                           ├── [8] A (clip = 6)
                           └── [9] B (clip = 6)
  ---------------------------------------------------------
      +-------+---------+-------------+
      | Index | Nom     | Clip Parent |
      +-------+---------+-------------+
      | 0     | Root    | no_clip     |
      | 1     | Float   | no_clip     |
      | 2     | Node    | no_clip     |
      | 3     | Clip 1  | no_clip     |
      | 4     | Clip 2  | 3           |
      | 5     | D       | 3           |
      | 6     | C       | 4           |
      | 7     | Clip 3  | 4           |
      | 8     | A       | 6           |
      | 9     | B       | 6           |
      +-------+---------+-------------+

      */

    app.setBackgroundColor(glm::vec4{1.0f});
    app.setRoot(root);

    return app.run();
}
