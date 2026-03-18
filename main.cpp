#include <iostream>
#include <list>
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <SFML/Window.hpp>
#define PI 3.14159265f
#define PI_Digrees 180.f

int main() {
    sf::RenderWindow window = sf::RenderWindow(sf::VideoMode({32 * 8, 32 * 8}), "physics engine");
    window.setVerticalSyncEnabled(true);
    window.setFramerateLimit(144);

    auto wSize = window.getSize();
    sf::View view(sf::FloatRect({0, 0}, {float(wSize.x), float(wSize.y)}));

    sf::SoundBuffer sbuffer;
    if (!sbuffer.loadFromFile(
        "/Users/dakshbeniwal/codemolde/sfml_phys/﻿Aria Math.mp3"))
        return -1;

    sf::Sound sound(sbuffer);

    sf::Texture textureView;

    if (!textureView.loadFromFile("/Users/dakshbeniwal/codemolde/sfml_phys/target_sprite2.png")) {
        std::cout << "Error loading texture\n";
    }
    textureView.setSmooth(true);
    sf::Sprite spriteView(textureView);
    spriteView.setOrigin({32 * .5, 32 * .5});

    view.setViewport(sf::FloatRect({0, 0}, {0.5f, 0.5f}));

    //top
    sf::Sprite topSprite(textureView);
    topSprite.setOrigin({32 * .5, 32 * .5});
    topSprite.setPosition({-80, -80});

    //left
    sf::Sprite leftSprite(textureView);
    leftSprite.setOrigin({32 * .5, 32 * .5});
    leftSprite.setPosition({80, -80});

    //bottom right
    sf::Sprite rightSprite(textureView);
    rightSprite.setOrigin({32 * .5, 32 * .5});
    rightSprite.setPosition({80, 80});

    //top
    sf::Sprite bleftSprite(textureView);
    bleftSprite.setOrigin({32 * .5, 32 * .5});
    bleftSprite.setPosition({-80, 80});

    sf::Texture sTexture("/Users/dakshbeniwal/codemolde/sfml_phys/target_sprite2.png");
    sf::Sprite sSprite(sTexture);
    sSprite.setOrigin({32 * .5, 32 * .5});

    sf::RenderTexture renderTexture({32,32});

    sf::CircleShape circleT(16);

    renderTexture.clear();
    renderTexture.draw(circleT);
    renderTexture.display();

    sf::Sprite spriteT(renderTexture.getTexture());

    if (!sf::Shader::isAvailable()) {
        return -1;
    }
    std::string vertexShader=
        "void main() {"\
        "gl_Position = gl_Vertex;"\
        "}";
    std::string fragmentShader=
        "void main() {"\
        "gl_FragColor = vec4(0.4,0.71,1,0.71);"\
        "}";

    sf::Texture textureBig("/Users/dakshbeniwal/codemolde/sfml_phys/ -3.jpg");

    sf::Sprite spriteBig(textureBig);
    spriteBig.setOrigin({736*.5f,920*.5f});

    sf::Shader shader;
    if (!shader.loadFromFile("/Users/dakshbeniwal/codemolde/sfml_phys/vertShader.vert", "/Users/dakshbeniwal/codemolde/sfml_phys/rippleShader.frag")) {
        return -1;
    }
    shader.setUniform("uTexture", textureBig);
    shader.setUniform("uPositionFreq",0.01f);
    shader.setUniform("uSpeed", 20.f);
    shader.setUniform("uStrength", .03f);



    // sf::CircleShape circle;
    // circle.setFillColor(sf::Color::White);
    // circle.setRadius(30);
    // circle.setOutlineColor(sf::Color::Blue);
    // circle.setOutlineThickness(5);

    // sf::ConvexShape triangle;
    // triangle.setFillColor(sf::Color::Blue);
    // triangle.setPointCount(3);
    // triangle.setPoint(0, sf::Vector2f(-300,-300));
    // triangle.setPoint(1, sf::Vector2f(300,-300));
    // triangle.setPoint(2, sf::Vector2f(300,300));

    std::string title;

    sf::Texture texture("/Users/dakshbeniwal/codemolde/sfml_phys/texture_background.png");
    texture.setRepeated(true);
    sf::Sprite sprite(texture);
    sprite.setColor(sf::Color(255, 255, 255, 128));
    sprite.setTextureRect(sf::IntRect({32, 32}, {32 * 8, 32 * 8}));

    sf::Texture texture2("/Users/dakshbeniwal/codemolde/sfml_phys/target_sprite2.png");
    texture2.setRepeated(true);
    texture2.setSmooth(true);
    sf::Sprite sprite2(texture2);
    sprite2.setTextureRect(sf::IntRect({32, 32}, {32 * 2, 32}));

    sf::Time elapsedTime = sf::seconds(4);
    sf::Clock clock;

    sf::Vector2i spriteSize(32, 32);
    sf::Texture spriteTexture("/Users/dakshbeniwal/codemolde/sfml_phys/animated_shadow_sprite.png");
    sf::Sprite spriteAnimation(spriteTexture);
    spriteAnimation.setTextureRect(sf::IntRect({0, 0}, {spriteSize.x, spriteSize.y}));
    int frameNum = 8;
    float animationDuration = 1;
    spriteAnimation.scale(sf::Vector2f(2, 2));
    /*sf::Vector2f velocity=sf::Vector2f(50,10);
    sf::Clock clock;


    sf::RectangleShape rectangle({760,80});
    rectangle.setFillColor(sf::Color::Red);
    rectangle.setOutlineColor(sf::Color::Black);
    rectangle.setOutlineThickness(20);
    rectangle.setPosition({20,500});

    sf::RectangleShape rectangle2({360,80});
    rectangle2.setFillColor(sf::Color::Red);
    rectangle2.setOutlineColor(sf::Color::Black);
    rectangle2.setOutlineThickness(20);
    rectangle2.setPosition({100,100});
    rectangle2.setRotation(sf::degrees(90.0));

    sf::RectangleShape rectangle3({80,360});
    rectangle3.setFillColor(sf::Color::Red);
    rectangle3.setOutlineColor(sf::Color::Black);
    rectangle3.setOutlineThickness(20);
    rectangle3.setPosition({700,100});
    rectangle2.setRotation(sf::degrees(90.0));

    sf::RectangleShape rectangle4({760,80});
    rectangle4.setFillColor(sf::Color::Red);
    rectangle4.setOutlineColor(sf::Color::Black);
    rectangle4.setOutlineThickness(20);
    rectangle4.setPosition({20,-20});*/
    sf::Clock clock1;

    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
            sf::Time deltaTime = clock.restart();
            elapsedTime += deltaTime;
            float timeAsSeconds = elapsedTime.asSeconds();
            int animFrame = static_cast<int>((timeAsSeconds / animationDuration) * frameNum) % frameNum;
            spriteAnimation.setTextureRect(sf::IntRect({animFrame * spriteSize.x, 0}, {spriteSize.x, spriteSize.y}));


            // if (event->is<sf::Event::MouseButtonPressed>()) {
            //     circle.setOutlineColor(sf::Color::Red);
            // }
            // if (event->is<sf::Event::MouseButtonReleased>()) {
            //     circle.setOutlineColor(sf::Color::Blue);
            // }
            //
            // if (event->is<sf::Event::KeyPressed>() && event->getIf<sf::Event::KeyPressed>()->code ==
            //     sf::Keyboard::Key::C) {
            //     circle.setRadius(circle.getRadius() + 10);
            // }

            if (const auto *typed = event->getIf<sf::Event::TextEntered>()) {
                title += static_cast<char>(typed->unicode);
            }
            if (event->is<sf::Event::KeyReleased>()) {
                if (event->getIf<sf::Event::KeyReleased>()->code == sf::Keyboard::Key::Enter) {
                    window.setTitle(title);
                    title = "";
                }
            }
            if (event->is<sf::Event::KeyPressed>()) {
                if (event->getIf<sf::Event::KeyPressed>()->code == sf::Keyboard::Key::S) {
                    sound.play();
                } else if (event->getIf<sf::Event::KeyPressed>()->code == sf::Keyboard::Key::P) {
                    sound.pause();
                }
            }
            // float dt=clock.restart().asSeconds()+1;
            //     sf::Vector2f pos=circle.getPosition();
            //
            //     if (pos.x<=0||pos.x+35*2>=window.getSize().x) {
            //         velocity.x=-velocity.x;
            //     }
            //     if (pos.y<=0||pos.y+35*2>=window.getSize().y) {
            //         velocity.y=-velocity.y;
            //     }
            //     circle.move(velocity*dt);
            view.setCenter(spriteView.getPosition());
            view.rotate(sf::degrees(2));
            //view.zoom(1.001);
            window.setView(view);
            if (event->is<sf::Event::KeyPressed>()) {
                if (event->getIf<sf::Event::KeyPressed>()->code == sf::Keyboard::Key::W) {
                    sSprite.move(sf::Vector2f(0, -10));
                }
                else if (event->getIf<sf::Event::KeyPressed>()->code == sf::Keyboard::Key::A) {
                    sSprite.move(sf::Vector2f(0, 10));
                }
                else if (event->getIf<sf::Event::KeyPressed>()->code == sf::Keyboard::Key::D) {
                    sSprite.move(sf::Vector2f(10, 0));
                }
                else if (event->getIf<sf::Event::KeyPressed>()->code == sf::Keyboard::Key::X) {
                    sSprite.move(sf::Vector2f(-10, 0));
                }
            }
            sf::Vector2f getSpritePos = sSprite.getPosition();
            sf::Listener::setPosition({getSpritePos.x, getSpritePos.y, 0});
            float spriteRotation = sSprite.getRotation().asDegrees() * PI / PI_Digrees;
            sf::Listener::setDirection({std::cos(spriteRotation), std::sin(spriteRotation), 0});
        }


        // sf::Vector2i mouse = sf::Mouse::getPosition(window);
        // sf::Vector2f m = sf::Vector2f(float(mouse.x)-15.0f, float(mouse.y)-10.0f);
        // circle.setPosition({m});


        window.clear(sf::Color::Blue);
        shader.setUniform("uTime", clock1.getElapsedTime().asSeconds());
        // window.draw(rectangle);
        // window.draw(rectangle2);
        // window.draw(rectangle3);
        // window.draw(rectangle4);
        // window.draw(circle);
        // window.draw(triangle);
        window.draw(spriteBig,&shader);
        window.draw(spriteAnimation);
        window.draw(spriteView);
        window.draw(topSprite);
        window.draw(leftSprite);
        window.draw(rightSprite);
        window.draw(bleftSprite,&shader);
        window.draw(sSprite);
        window.draw(spriteT);
        // window.draw(sprite2);
        // window.draw(sprite);
        window.display();
    }


    return 0;
}
