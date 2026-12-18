
#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>
#include <ctime>
#include <cstdlib>

using namespace sf;

const int N = 6;
int ts = 54; // Tile size - حجم المربع

Vector2f offset(65, 55);

Vector2i Up(0, -1);
Vector2i Down(0, 1);
Vector2i Right(1, 0);
Vector2i Left(-1, 0);

Vector2i DIR[4] = {Up, Right, Down, Left};

// Pipe structure - تركيب الماسورة
struct pipe
{
    std::vector<Vector2i> dirs;
    int orientation = 0;
    float angle = 0;
    bool on = false;

    // Rotate pipe - تدوير الماسورة
    void rotate()
    {
        for (int i = 0; i < dirs.size(); i++)
        {
            if (dirs[i] == Up)
                dirs[i] = Right;
            else if (dirs[i] == Right)
                dirs[i] = Down;
            else if (dirs[i] == Down)
                dirs[i] = Left;
            else if (dirs[i] == Left)
                dirs[i] = Up;
        }
    }

    // Check connection - فحص الاتصال
    bool isConnect(Vector2i dir)
    {
        for (auto d : dirs)
            if (d == dir)
                return true;

        return false;
    }
};

pipe grid[N][N];

// Get cell - الوصول إلى المربع
pipe& cell(Vector2i v)
{
    return grid[v.x][v.y];
}

// Check boundaries - فحص حدود الشبكة
bool isOut(Vector2i v)
{
    return !IntRect(0, 0, N, N).contains(v);
}

// Generate puzzle - إنشاء اللغز
void generatePuzzle()
{
    std::vector<Vector2i> nodes;

    nodes.push_back(Vector2i(rand() % N, rand() % N));

    while (!nodes.empty())
    {
        int n = rand() % nodes.size();

        Vector2i v = nodes[n];
        Vector2i d = DIR[rand() % 4];

        if (cell(v).dirs.size() == 3)
        {
            nodes.erase(nodes.begin() + n);
            continue;
        }

        if (cell(v).dirs.size() == 2)
            if (rand() % 50)
                continue;

        bool complete = true;

        for (auto D : DIR)
        {
            if (!isOut(v + D) && cell(v + D).dirs.empty())
                complete = false;
        }

        if (complete)
        {
            nodes.erase(nodes.begin() + n);
            continue;
        }

        if (isOut(v + d))
            continue;

        if (!cell(v + d).dirs.empty())
            continue;

        cell(v).dirs.push_back(d);
        cell(v + d).dirs.push_back(-d);

        nodes.push_back(v + d);
    }
}

// Drop connection - توصيل الكهرباء
void drop(Vector2i v)
{
    if (cell(v).on)
        return;

    cell(v).on = true;

    for (auto d : DIR)
    {
        if (!isOut(v + d))
        {
            if (cell(v).isConnect(d) &&
                cell(v + d).isConnect(-d))
            {
                drop(v + d);
            }
        }
    }
}

int main()
{
    srand(static_cast<unsigned int>(time(0)));

    // Main window - النافذة الرئيسية
    RenderWindow app(
        VideoMode(390, 390),
        "The Pipe Puzzle!"
    );

    // Custom window icon - أيقونة النافذة
    Image icon;

if (!icon.loadFromFile("unnamed.png"))
{
    std::cout << "Failed to load icon.jpeg\n";
}
else
{

    app.setIcon(
        icon.getSize().x,
        icon.getSize().y,
        icon.getPixelsPtr()
    );
}

  
    // Load textures - تحميل الصور
    Texture t1, t2, t3, t4;

    if (!t1.loadFromFile("images/background.png") ||
        !t2.loadFromFile("images/comp.png") ||
        !t3.loadFromFile("images/server.png") ||
        !t4.loadFromFile("images/pipes.png"))
    {
        std::cout << "Error loading game images!\n";
        return -1;
    }

    t4.setSmooth(true);

    // Sprites - تجهيز الصور
    Sprite sBackground(t1);
    Sprite sComp(t2);
    Sprite sServer(t3);
    Sprite sPipe(t4);

    sPipe.setOrigin(27, 27);
    sComp.setOrigin(18, 18);
    sServer.setOrigin(20, 20);


    // Generate puzzle - إنشاء اللعبة
    generatePuzzle();

    // Calculate orientation - تحديد اتجاه المواسير
    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            pipe& p = grid[j][i];

            for (int n = 4; n > 0; n--)
            {
                std::string s = "";

                for (auto d : DIR)
                    s += p.isConnect(d) ? '1' : '0';

                if (s == "0011" ||
                    s == "0111" ||
                    s == "0101" ||
                    s == "0010")
                {
                    p.orientation = n;
                }

                p.rotate();
            }

            // Shuffle pipes - خلط المواسير
            for (int n = 0; n < rand() % 4; n++)
            {
                grid[j][i].orientation++;
                grid[j][i].rotate();
            }
        }
    }

    // Server position - مكان السيرفر
    Vector2i servPos;

    do
    {
        servPos = Vector2i(rand() % N, rand() % N);
    }
    while (cell(servPos).dirs.size() == 1);

    sServer.setPosition(Vector2f(servPos * ts));
    sServer.move(offset);

    // Game loop - حلقة تشغيل اللعبة
    while (app.isOpen())
    {
        Event e;

        while (app.pollEvent(e))
        {
            if (e.type == Event::Closed)
                app.close();

            // Mouse click - الضغط بالماوس
            if (e.type == Event::MouseButtonPressed &&
                e.mouseButton.button == Mouse::Left)
            {
                Vector2i pos =
                    Mouse::getPosition(app) +
                    Vector2i(ts / 2, ts / 2) -
                    Vector2i(offset);

                pos /= ts;

                if (isOut(pos))
                    continue;

                // Rotate selected pipe
                cell(pos).orientation++;
                cell(pos).rotate();

                // Reset connections
                for (int i = 0; i < N; i++)
                {
                    for (int j = 0; j < N; j++)
                    {
                        grid[j][i].on = false;
                    }
                }

                // Recalculate electricity
                drop(servPos);
            }
        }

        // Draw - الرسم
        app.clear();

        app.draw(sBackground);

        for (int i = 0; i < N; i++)
        {
            for (int j = 0; j < N; j++)
            {
                pipe& p = grid[j][i];

                int kind = p.dirs.size();

                if (kind == 2 && p.dirs[0] == -p.dirs[1])
                    kind = 0;

                // Pipe animation
                p.angle += 5;

                if (p.angle > p.orientation * 90)
                    p.angle = p.orientation * 90;

                sPipe.setTextureRect(
                    IntRect(ts * kind, 0, ts, ts)
                );

                sPipe.setRotation(p.angle);

                sPipe.setPosition(j * ts, i * ts);
                sPipe.move(offset);

                app.draw(sPipe);

                // Computer - الكمبيوتر
                if (kind == 1)
                {
                    if (p.on)
                    {
                        sComp.setTextureRect(
                            IntRect(53, 0, 36, 36)
                        );
                    }
                    else
                    {
                        sComp.setTextureRect(
                            IntRect(0, 0, 36, 36)
                        );
                    }

                    sComp.setPosition(j * ts, i * ts);
                    sComp.move(offset);

                    app.draw(sComp);
                }
            }
        }

        // Draw server - رسم السيرفر
        app.draw(sServer);

        app.display();
    }

    return 0;
}
