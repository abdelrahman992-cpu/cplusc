#include <SFML/Graphics.hpp>
#include <box2d/box2d.h>

#include <iostream>

using namespace sf;

const float SCALE = 30.f;
const float DEG = 57.29577f;

b2Vec2 Gravity(0.f, 9.8f);
b2World World(Gravity);

// Create static walls
void setWall(float x, float y, float w, float h)
{
    b2PolygonShape gr;
    gr.SetAsBox((w / 2.f) / SCALE, (h / 2.f) / SCALE);

    b2BodyDef bdef;
    bdef.position.Set(x / SCALE, y / SCALE);

    b2Body* ground = World.CreateBody(&bdef);
    ground->CreateFixture(&gr, 1.f);
}

int main()
{
    RenderWindow window(
        VideoMode(800, 600),
        "Volleyball Game!"
    );

    window.setFramerateLimit(60);
    window.setSize(Vector2u(640, 480));

    // Load textures
    Texture t1, t2, t3;

    if (!t1.loadFromFile("images/background.png") ||
        !t2.loadFromFile("images/ball.png") ||
        !t3.loadFromFile("images/blobby.png"))
    {
        std::cerr << "Error: Cannot load game images!\n";
        return 1;
    }

    t1.setSmooth(true);
    t2.setSmooth(true);
    t3.setSmooth(true);

    Sprite sBackground(t1);
    Sprite sBall(t2);
    Sprite sPlayer(t3);

    sPlayer.setOrigin(75.f / 2.f, 90.f / 2.f);
    sBall.setOrigin(32.f, 32.f);

    // Box2D walls
    setWall(400, 520, 2000, 10);
    setWall(400, 450, 10, 170);
    setWall(0, 0, 10, 2000);
    setWall(800, 0, 10, 2000);

    // Players
    b2Body* pBody[2];

    for (int i = 0; i < 2; i++)
    {
        b2BodyDef bdef;
        bdef.type = b2_dynamicBody;
        bdef.position.Set(20.f * i, 2.f);

        b2Body* body = World.CreateBody(&bdef);

        b2CircleShape circle;
        circle.m_radius = 32.f / SCALE;
        circle.m_p.Set(0.f, 13.f / SCALE);

        b2FixtureDef fixture;
        fixture.shape = &circle;
        fixture.density = 5.f;
        body->CreateFixture(&fixture);

        circle.m_radius = 25.f / SCALE;
        circle.m_p.Set(0.f, -20.f / SCALE);

        body->CreateFixture(&fixture);

        body->SetFixedRotation(true);

        pBody[i] = body;
    }

    // Ball
    b2BodyDef ballDef;
    ballDef.type = b2_dynamicBody;
    ballDef.position.Set(5.f, 1.f);

    b2CircleShape ballShape;
    ballShape.m_radius = 32.f / SCALE;

    b2FixtureDef ballFixture;
    ballFixture.shape = &ballShape;
    ballFixture.restitution = 0.95f;
    ballFixture.density = 0.2f;

    b2Body* ball = World.CreateBody(&ballDef);
    ball->CreateFixture(&ballFixture);

    // Game loop
    while (window.isOpen())
    {
        Event e;

        while (window.pollEvent(e))
        {
            if (e.type == Event::Closed)
                window.close();
        }

        // Physics
        for (int n = 0; n < 2; n++)
        {
            World.Step(1.f / 60.f, 8, 3);
        }

        // Player 1 controls: Arrow keys
        b2Vec2 pos = pBody[0]->GetPosition();
        b2Vec2 vel = pBody[0]->GetLinearVelocity();

        if (Keyboard::isKeyPressed(Keyboard::Right))
            vel.x = 5.f;

        if (Keyboard::isKeyPressed(Keyboard::Left))
            vel.x = -5.f;

        if (Keyboard::isKeyPressed(Keyboard::Up))
        {
            if (pos.y * SCALE >= 463.f)
                vel.y = -13.f;
        }

        if (!Keyboard::isKeyPressed(Keyboard::Right) &&
            !Keyboard::isKeyPressed(Keyboard::Left))
        {
            vel.x = 0.f;
        }

        pBody[0]->SetLinearVelocity(vel);

        // Player 2 controls: WASD
        pos = pBody[1]->GetPosition();
        vel = pBody[1]->GetLinearVelocity();

        if (Keyboard::isKeyPressed(Keyboard::D))
            vel.x = 5.f;

        if (Keyboard::isKeyPressed(Keyboard::A))
            vel.x = -5.f;

        if (Keyboard::isKeyPressed(Keyboard::W))
        {
            if (pos.y * SCALE >= 463.f)
                vel.y = -13.f;
        }

        if (!Keyboard::isKeyPressed(Keyboard::D) &&
            !Keyboard::isKeyPressed(Keyboard::A))
        {
            vel.x = 0.f;
        }

        pBody[1]->SetLinearVelocity(vel);

        // Limit ball speed
        vel = ball->GetLinearVelocity();

        if (vel.Length() > 15.f)
        {
            ball->SetLinearVelocity(
                (15.f / vel.Length()) * vel
            );
        }

        // Drawing
        window.clear(Color::Black);

        sBackground.setPosition(0.f, 0.f);
        window.draw(sBackground);

        // Draw player 1
        pos = pBody[0]->GetPosition();

        sPlayer.setPosition(pos.x * SCALE, pos.y * SCALE);
        sPlayer.setRotation(pBody[0]->GetAngle() * DEG);
        sPlayer.setColor(Color::Red);

        window.draw(sPlayer);

        // Draw player 2
        pos = pBody[1]->GetPosition();

        sPlayer.setPosition(pos.x * SCALE, pos.y * SCALE);
        sPlayer.setRotation(pBody[1]->GetAngle() * DEG);
        sPlayer.setColor(Color::Green);

        window.draw(sPlayer);

        // Draw ball
        pos = ball->GetPosition();

        sBall.setPosition(pos.x * SCALE, pos.y * SCALE);
        sBall.setRotation(ball->GetAngle() * DEG);

        window.draw(sBall);

        window.display();
    }

    return 0;
}
