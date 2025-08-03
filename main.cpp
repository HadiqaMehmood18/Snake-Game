#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <SFML/System.hpp>
#include <SFML/Audio.hpp>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <sstream>
#include <fstream>
using namespace std;
int score = 0;
sf::Font font;
sf::Text scoreText;
string playerName = "";
bool wrapAroundBorders = false; // New flag to enable/disable wrap-around
// In main()
sf::Clock gameClock; // Clock for tracking time
sf::Time elapsedTime; // Time since the game started
// Direction enum
enum Direction { STOP = 0, LEFT, RIGHT, UP, DOWN };
// Structure to define each segment of the snake
struct SnakeSegment {
    sf::CircleShape segment; // Shape of the segment
    SnakeSegment* next;
    // Pointer to the next segment
    sf::Texture texture;
    SnakeSegment(int blockSize) : next(nullptr) {
        segment.setRadius(blockSize / 2);

        if (!texture.loadFromFile("snake.jpg")) {
            cout << "Could not load texture for snake segment!" << endl;
        }
        else {
            segment.setTexture(&texture); // Apply texture
        }
    }
};
class SpecialFood {
public:
    sf::Sprite sprite;
    sf::Texture texture;
    bool isActive; // If the special food is active on the screen
    sf::Clock timer; // Timer to keep track of how long the food has been active
    SpecialFood() {
        isActive = false;
        if (!texture.loadFromFile("golden.png")) {
            cout << "Error loading special food texture" << endl;
        }
        sprite.setTexture(texture);
        sprite.setScale(0.1f, 0.1f); // Adjust size to fit with the snake
    }
    void spawn() {
        // Randomly place the special food on the grid
        int x = rand() % 50; // Example size of the grid (50x50 grid)
        int y = rand() % 50;
        sprite.setPosition(x * 20, y * 20); // Adjust the position scale
        isActive = true;
        timer.restart(); // Reset the timer when the food spawns
    }
    void update() {
        if (isActive && timer.getElapsedTime().asSeconds() > 7) {
            isActive = false; // Deactivate after 10 seconds
        }
    }
    void draw(sf::RenderWindow& window) {
        if (isActive) {
            window.draw(sprite); // Draw the special food
        }
    }
};
// Snake class
class Snake {
public:
    Snake(int blockSize) : blockSize(blockSize), direction(STOP), grow(0) {
        head = new SnakeSegment(blockSize);
        head->segment.setPosition(0, 300); // Start the snake on the left
    }
    ~Snake() {
        while (head) {
            SnakeSegment* temp = head;
            head = head->next;
            delete temp;
        }
    }
    void move() {
        if (direction == STOP) return;
        // Create a new head segment based on the current direction
        SnakeSegment* newHead = new SnakeSegment(blockSize);
        sf::Vector2f newHeadPosition = head->segment.getPosition();
        switch (direction) {
        case LEFT: newHeadPosition.x -= blockSize; break;
        case RIGHT: newHeadPosition.x += blockSize; break;
        case UP: newHeadPosition.y -= blockSize; break;
        case DOWN: newHeadPosition.y += blockSize; break;
        }
        if (wrapAroundBorders) {
            // Wrap around the screen borders for easy and medium levels
            if (newHeadPosition.x < 0) newHeadPosition.x = 800 - blockSize;
            if (newHeadPosition.x >= 800) newHeadPosition.x = 0;
            if (newHeadPosition.y < 0) newHeadPosition.y = 600 - blockSize;
            if (newHeadPosition.y >= 600) newHeadPosition.y = 0;
        }
        newHead->segment.setPosition(newHeadPosition);
        newHead->next = head; // Link the new head to the current head
        head = newHead; // Move head pointer to the new head
        // Remove the tail if not growing
        if (grow > 0) {
            grow--;
        }
        else {
            removeTail(); // Remove the last segment
        }
    }
    void setDirection(Direction newDirection) {
        // Prevent the snake from going in the opposite direction
        if ((newDirection == LEFT && direction != RIGHT) ||
            (newDirection == RIGHT && direction != LEFT) ||
            (newDirection == UP && direction != DOWN) ||
            (newDirection == DOWN && direction != UP)) {
            direction = newDirection;
        }
    }
    void growSnake() {
        grow += 1; // Increase the grow variable
    }
    bool checkCollision() {
        // Check for collision with self
        SnakeSegment* current = head->next; // Start from the second segment
        while (current) {
            if (head->segment.getGlobalBounds().intersects(current->segment.getGlobalBounds())) {
                return true; // Collision with itself
            }
            current = current->next; // Move to the next segment
        }
        // Check for collision with window boundaries
        sf::Vector2f headPosition = head->segment.getPosition();
        if (headPosition.x < 0 || headPosition.x >= 800 || headPosition.y < 0 || headPosition.y >= 600) {
            return true; // Collision with walls
        }
        return false;
    }
    void draw(sf::RenderWindow& window) {
        SnakeSegment* current = head;
        while (current) {
            window.draw(current->segment); // Draw each segment of the snake
            current = current->next; // Move to the next segment
        }
    }
    sf::Vector2f getHeadPosition() {
        return head->segment.getPosition(); // Return the position of the head segment
    }
private:
    SnakeSegment* head; // Pointer to the head segment
    Direction direction;
    int grow;
    int blockSize;
    void removeTail() {
        // Remove the last segment
        SnakeSegment* current = head;
        while (current->next && current->next->next) {
            current = current->next; // Move to the second last segment
        }
        delete current->next; // Delete the last segment
        current->next = nullptr; // Set next of second last segment to null
    }
};
// Food class
class Food {
public:
    Food(int blockSize) : blockSize(blockSize) {
        // Load the texture for the food
        if (!foodTexture.loadFromFile("fruit.png")) {
            cout << "Could not load food image!" << endl;
        }
        // Set the sprite with the texture
        foodSprite.setTexture(foodTexture);
        // Scale the sprite to match the block size
        foodSprite.setScale(
            static_cast<float>(blockSize) / foodTexture.getSize().x,
            static_cast<float>(blockSize) / foodTexture.getSize().y
        );
        // Spawn food initially
        spawn();
    }
    void spawn() {
        // Generate random position within window bounds
        int x = (rand() % (800 / blockSize)) * blockSize; // Assuming a window width of 800
        int y = (rand() % (600 / blockSize)) * blockSize; // Assuming a window height of 600

        // Set the position of the food sprite
        foodSprite.setPosition(x, y);
    }
    sf::Sprite& getFoodSprite() {
        return foodSprite; // Return the food sprite
    }
private:
    int blockSize; // Size of each grid block
    sf::Texture foodTexture; // Texture for the food
    sf::Sprite foodSprite;   // Sprite to display the food
};
// Function to display the welcome screen
void showWelcomeScreen(sf::RenderWindow& window) {
    // Load background image
    sf::Texture backgroundTexture;
    if (!backgroundTexture.loadFromFile("background12.jpg")) {
        std::cout << "Could not load background image!" << std::endl;
        return;
    }
    sf::Sprite backgroundSprite(backgroundTexture);
    // Center the background image
    sf::Vector2u windowSize = window.getSize();
    sf::Vector2u textureSize = backgroundTexture.getSize();
    backgroundSprite.setPosition(
        (windowSize.x - textureSize.x) / 2.0f,
        (windowSize.y - textureSize.y) / 2.0f
    );
    // Load font
    sf::Font font;
    if (!font.loadFromFile("KOMIKAX_.ttf")) {
        cout << "Could not load font!" << endl;
        return;
    }
    // Create welcome text
    sf::Text welcomeText;
    welcomeText.setFont(font);
    welcomeText.setString("Welcome to Snake Game!");
    welcomeText.setCharacterSize(30); // Larger font size for emphasis
    welcomeText.setFillColor(sf::Color::White); // Main text color
    welcomeText.setStyle(sf::Text::Bold); // Make the text bold
    welcomeText.setPosition(180, 200);

    // Create shadow for 3D effect
    sf::Text shadowText = welcomeText;
    shadowText.setFillColor(sf::Color(0, 0, 0, 128)); // Semi-transparent black for shadow
    shadowText.setPosition(welcomeText.getPosition().x + 5, welcomeText.getPosition().y + 5);

    // Create a black rectangle behind the text (3D box effect)
    sf::RectangleShape textBox(sf::Vector2f(welcomeText.getLocalBounds().width + 20, welcomeText.getLocalBounds().height + 20)); // Box around text
    textBox.setFillColor(sf::Color(0, 0, 0, 180)); // Semi-transparent black for the box
    textBox.setPosition(welcomeText.getPosition().x - 10, welcomeText.getPosition().y - 10); // Position box behind text
    textBox.setOutlineThickness(3);
    textBox.setOutlineColor(sf::Color(255, 255, 255, 100)); // Light outline for the 3D effect
    // Pulsating animation for the text and box
    float scale = 1.0f;
    bool growing = true;
    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
            }
            if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Enter) {
                return; // Exit the welcome screen
            }
        }
        // Update text and box scale for pulsating effect
        if (growing) {
            scale += 0.01f;
            if (scale > 1.2f) growing = false;
        }
        else {
            scale -= 0.01f;
            if (scale < 1.0f) growing = true;
        }
        // Apply the same scale to the text and box
        welcomeText.setScale(scale, scale);
        textBox.setScale(scale, scale);
        // Reposition the box to center it around the text
        textBox.setPosition(welcomeText.getPosition().x - 10 * scale, welcomeText.getPosition().y - 10 * scale);
        // Render everything
        window.clear();
        window.draw(backgroundSprite);
        // Draw the black box with the shadow behind the text
        window.draw(textBox); // Draw the 3D box behind the text
        window.draw(shadowText); // Draw the shadow
        window.draw(welcomeText); // Draw the welcome text
        window.display();
    }
}
void showGameRules(sf::RenderWindow& window) {
    // Load background image
    sf::Texture backgroundTexture;
    if (!backgroundTexture.loadFromFile("rules.jpg")) {
        cout << "Could not load background image!" << endl;
        return;
    }
    sf::Sprite backgroundSprite(backgroundTexture);
    // Load font for displaying the text
    sf::Font font;
    if (!font.loadFromFile("Hey Comic.ttf")) {
        cout << "Could not load font!" << endl;
        return;
    }
    // Game rules in a vector for animated display
    vector<string> rules = {
        "Game Rules ",
        "- Use arrow keys to control the snake.",
        "- Eat the food to grow.",
        "- Do not run into yourself or the walls.",
        "- Press Enter to start the game."
    };
    // Create a text object for each rule
    vector<sf::Text> rulesText;
    for (size_t i = 0; i < rules.size(); ++i) {
        sf::Text text;
        text.setFont(font);
        text.setString(rules[i]);
        text.setCharacterSize(30);
        text.setFillColor(sf::Color::White); // White text for better contrast
        text.setPosition(100, 150 + i * 80); // Spaced out vertically
        rulesText.push_back(text);
    }
    // Create 3D-style text boxes with shadow effects
    sf::RectangleShape textBox(sf::Vector2f(600, 50));
    textBox.setFillColor(sf::Color(0, 0, 0, 180)); // Darker background for text box
    textBox.setOutlineThickness(3);  // Outline for 3D effect
    textBox.setOutlineColor(sf::Color(255, 255, 255, 100)); // Lighter outline for 3D effect
    sf::RectangleShape textBoxShadow(sf::Vector2f(600, 50));  // Shadow for the box
    textBoxShadow.setFillColor(sf::Color(0, 0, 0, 100)); // Shadow color
    textBoxShadow.setOutlineThickness(3);
    textBoxShadow.setOutlineColor(sf::Color(0, 0, 0, 100));  // Dark shadow outline
    // Animation variables
    size_t currentRule = 0;
    sf::Clock clock;
    float animationDelay = 1.0f; // Delay before showing the next rule
    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
            }
            if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Enter) {
                return; // Exit the rules screen
            }
        }
        // Update animation to show rules one by one
        if (currentRule < rulesText.size() && clock.getElapsedTime().asSeconds() > animationDelay) {
            currentRule++;
            clock.restart();
        }
        // Clear the window and draw background
        window.clear();
        window.draw(backgroundSprite);
        // Draw the shadowed boxes and text up to the current rule
        for (size_t i = 0; i < currentRule; ++i) {
            textBoxShadow.setPosition(rulesText[i].getPosition().x + 5, rulesText[i].getPosition().y + 5); // Position shadow slightly offset
            window.draw(textBoxShadow); // Draw shadow behind the box
            textBox.setPosition(rulesText[i].getPosition().x, rulesText[i].getPosition().y); // Position the box
            window.draw(textBox); // Draw the box
            window.draw(rulesText[i]); // Draw the actual rule text on top of the box
        }
        window.display();
    }
}
// Function to show intro animation
void showIntroAnimation(sf::RenderWindow& window) {
    Snake snake(20);  // Snake block size 20
    window.setFramerateLimit(30); // 30 FPS limit

    // Set snake to have 9 segments initially
    for (int i = 0; i < 8; ++i) {  // Adding 8 more segments (9 total including head)
        snake.growSnake();
    }

    // Set the initial direction of the snake to the right
    snake.setDirection(RIGHT);

    // Load background texture
    sf::Texture animationTexture;
    if (!animationTexture.loadFromFile("animation.jpg")) {
        cout << "Could not load animation background image!" << endl;
        return;
    }
    sf::Sprite animationSprite(animationTexture); // Create a sprite for the background

    // Load font
    sf::Font font;
    if (!font.loadFromFile("Hey Comic.ttf")) {
        cout << "Could not load font!" << endl;
        return;
    }

    // Create the intro text
    sf::Text animationText;
    animationText.setFont(font);
    animationText.setString("Get ready for the ultimate Snake adventure!\n\nGrow longer and beat the challenge!");
    animationText.setCharacterSize(30);
    animationText.setFillColor(sf::Color::White);
    animationText.setPosition(100, 50); // Position at the top center

    // Bounce effect variables
    float bounceOffset = 0;
    float bounceSpeed = 0.5f; // Speed of the bounce
    bool bouncingUp = true;

    // Animation loop
    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
            }
        }

        // Move the snake
        snake.move();

        // Update bounce effect
        if (bouncingUp) {
            bounceOffset += bounceSpeed; // Move up
            if (bounceOffset >= 10) { // Bounce height
                bouncingUp = false; // Change direction
            }
        }
        else {
            bounceOffset -= bounceSpeed; // Move down
            if (bounceOffset <= 0) { // Reset to original position
                bouncingUp = true; // Change direction
            }
        }

        // Update the position of the text based on bounceOffset
        animationText.setPosition(100, 50 + bounceOffset);

        // Clear the window and draw the background
        window.clear();
        window.draw(animationSprite);
        window.draw(animationText);
        snake.draw(window); // Draw the snake

        // Display everything
        window.display();

        // Break out of the loop if the snake reaches a certain position (e.g., center of the screen)
        if (snake.getHeadPosition().x > 800) {
            break;
        }
    }
}
struct PlayerData {
    string name;
    int score;
    float time;
};
// Function to read data from file
vector<PlayerData> readGameData(const string& filename) {
    vector<PlayerData> data;
    ifstream inFile(filename);
    if (!inFile) {
        cout << "Error opening file!" << endl;
        return data;
    }
    string line;
    while (getline(inFile, line)) {
        istringstream iss(line);
        PlayerData player;
        string temp;
        // Parsing data
        getline(iss, temp, ':'); // Skip "Player"
        getline(iss, player.name, ',');
        player.name.erase(0, 1); // Remove leading space

        getline(iss, temp, ':'); // Skip " Score"
        iss >> player.score;
        getline(iss, temp, ':'); // Skip " Time"
        iss >> player.time;

        data.push_back(player);
    }
    inFile.close();
    return data;
}
void drawGraph(const vector<PlayerData>& data, sf::RenderWindow& window) {
    sf::Font font;
    if (!font.loadFromFile("arial.ttf")) {
        cout << "Error loading font!" << endl;
        return;
    }

    // Title
    sf::Text title("Player Scores", font, 24);
    title.setPosition(300, 10); // Centered title
    title.setFillColor(sf::Color::White);

    // Axes
    sf::RectangleShape xAxis(sf::Vector2f(700, 2));
    sf::RectangleShape yAxis(sf::Vector2f(2, 400));
    xAxis.setPosition(50, 500);
    yAxis.setPosition(50, 100);
    xAxis.setFillColor(sf::Color::White);
    yAxis.setFillColor(sf::Color::White);

    // Draw grid lines and y-axis labels
    for (int i = 1; i <= 10; ++i) {
        float y = 500 - (i * 40);
        sf::Vertex line[] = {
            sf::Vertex(sf::Vector2f(50, y), sf::Color(100, 100, 100)),
            sf::Vertex(sf::Vector2f(750, y), sf::Color(100, 100, 100))
        };
        window.draw(line, 2, sf::Lines);

        // Y-axis labels
        sf::Text yLabel(std::to_string(i * 10), font, 12);
        yLabel.setPosition(20, y - 10);
        yLabel.setFillColor(sf::Color::White);
        window.draw(yLabel);
    }

    // Player bar chart
    float xSpacing = 650.0f / data.size();
    float maxScore = 0;
    for (const auto& player : data) {
        if (player.score > maxScore) maxScore = player.score;
    }
    if (maxScore == 0) maxScore = 1; // Prevent division by zero

    float x = 70.0f; // Start position for bars
    for (const auto& player : data) {
        float normalizedScore = (player.score / maxScore) * 400;

        // Draw bar
        sf::RectangleShape bar(sf::Vector2f(xSpacing - 20, normalizedScore));
        bar.setFillColor(sf::Color::Green);
        bar.setPosition(x, 500 - normalizedScore);
        window.draw(bar);

        // Draw player name
        sf::Text playerName(player.name, font, 12);
        playerName.setPosition(x + 5, 510);
        playerName.setFillColor(sf::Color::White);
        playerName.setRotation(45); // Rotate text to fit better
        window.draw(playerName);

        x += xSpacing;
    }

    // Draw axes, grid, and title
    window.draw(title);
    window.draw(xAxis);
    window.draw(yAxis);

    // X-axis label
    sf::Text xLabel("Players", font, 16);
    xLabel.setPosition(400, 550);
    xLabel.setFillColor(sf::Color::White);
    window.draw(xLabel);

    // Y-axis label
    sf::Text yLabel("Scores", font, 16);
    yLabel.setPosition(10, 250);
    yLabel.setFillColor(sf::Color::White);
    yLabel.setRotation(-90); // Vertical text
    window.draw(yLabel);
}

// Function to show the difficulty selection screen
void showDifficultySelection(sf::RenderWindow& window, int& snakeSpeed) {
    // Load background texture
    sf::Texture backgroundTexture;
    if (!backgroundTexture.loadFromFile("background1.jpg")) {
        cout << "Could not load background image!" << endl;
        return;
    }
    sf::Sprite backgroundSprite(backgroundTexture);
    // Load font
    sf::Font font;
    if (!font.loadFromFile("Hey Comic.ttf")) {
        cout << "Could not load font!" << endl;
        return;
    }
    // Define button properties
    sf::RectangleShape buttons[4];
    sf::Text buttonTexts[4];
    string labels[] = { "Easy", "Medium", "Hard", "Show Graph" };
    int buttonWidth = 300, buttonHeight = 60;
    float startX = window.getSize().x / 2 - buttonWidth / 2;
    float startY = 200;
    for (int i = 0; i < 4; ++i) {
        // Set up buttons
        buttons[i].setSize(sf::Vector2f(buttonWidth, buttonHeight));
        buttons[i].setFillColor(sf::Color(0, 128, 255)); // Default blue
        buttons[i].setOutlineColor(sf::Color::White);
        buttons[i].setOutlineThickness(2);
        buttons[i].setPosition(startX, startY + i * (buttonHeight + 20));
        // Set up button texts
        buttonTexts[i].setFont(font);
        buttonTexts[i].setString(labels[i]);
        buttonTexts[i].setCharacterSize(25);
        buttonTexts[i].setFillColor(sf::Color::White);
        // Center text within buttons
        sf::FloatRect textBounds = buttonTexts[i].getGlobalBounds();
        buttonTexts[i].setPosition(
            startX + (buttonWidth - textBounds.width) / 2,
            startY + i * (buttonHeight + 20) + (buttonHeight - textBounds.height) / 2 - 5
        );
    }
    bool selectionMade = false; // To track if a difficulty is selected
    while (window.isOpen() && !selectionMade) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
            }
            if (event.type == sf::Event::MouseButtonPressed) {
                for (int i = 0; i < 4; ++i) {
                    if (buttons[i].getGlobalBounds().contains(window.mapPixelToCoords(sf::Mouse::getPosition(window)))) {
                        if (i == 0) {
                            snakeSpeed = 100; // Easy
                            selectionMade = true;
                        }
                        else if (i == 1) {
                            snakeSpeed = 75; // Medium
                            selectionMade = true;
                        }
                        else if (i == 2) {
                            snakeSpeed = 50; // Hard
                            selectionMade = true;
                        }
                        else if (i == 3) { // Show Graph
                            auto data = readGameData("game_data.txt");
                            if (!data.empty()) {
                                sf::RenderWindow graphWindow(sf::VideoMode(800, 600), "Player Scores Graph");
                                while (graphWindow.isOpen()) {
                                    sf::Event graphEvent;
                                    while (graphWindow.pollEvent(graphEvent)) {
                                        if (graphEvent.type == sf::Event::Closed) {
                                            graphWindow.close();
                                        }
                                    }
                                    graphWindow.clear();
                                    drawGraph(data, graphWindow);
                                    graphWindow.display();
                                }
                            }
                            else {
                                cout << "No data to display!" << endl;
                            }
                        }
                    }
                }
            }
        }
        // Hover effect for buttons
        for (int i = 0; i < 4; ++i) {
            if (buttons[i].getGlobalBounds().contains(window.mapPixelToCoords(sf::Mouse::getPosition(window)))) {
                buttons[i].setFillColor(sf::Color(0, 150, 255)); // Lighter blue on hover
            }
            else {
                buttons[i].setFillColor(sf::Color(0, 128, 255)); // Default blue
            }
        }
        // Render the screen
        window.clear();
        window.draw(backgroundSprite);
        for (int i = 0; i < 4; ++i) {
            window.draw(buttons[i]);
            window.draw(buttonTexts[i]);
        }
        window.display();
    }
}
void restartGame(sf::RenderWindow& window, int& snakeSpeed, std::string& playerName) {
    // Reset any necessary game state variables here
    // For example, you might want to reset score, elapsed time, etc.
    score = 0; // Reset score
    elapsedTime = sf::Time::Zero; // Reset elapsed time

    // Show the difficulty selection screen again
    showDifficultySelection(window, snakeSpeed);
}

void showFinalScore(sf::RenderWindow& window, int score, sf::Time elapsedTime, int& snakeSpeed, std::string& playerName) {
    // Load background image
    sf::Texture backgroundTexture;
    if (!backgroundTexture.loadFromFile("game.jpg")) {
        cout << "Could not load background image!" << endl;
        return;
    }
    sf::Sprite backgroundSprite(backgroundTexture);

    // Load font
    sf::Font font;
    if (!font.loadFromFile("KOMIKAX_.ttf")) {
        cout << "Could not load font!" << endl;
        return;
    }

    // Semi-transparent overlay box
    sf::RectangleShape overlayBox(sf::Vector2f(600, 400)); // Slightly larger box
    overlayBox.setFillColor(sf::Color(0, 0, 0, 200)); // Black with transparency
    overlayBox.setPosition(window.getSize().x / 2 - overlayBox.getSize().x / 2,
        window.getSize().y / 2 - overlayBox.getSize().y / 2);

    // Final Score Text
    sf::Text finalScoreText;
    finalScoreText.setFont(font);
    finalScoreText.setString("GAME OVER");
    finalScoreText.setCharacterSize(50);
    finalScoreText.setFillColor(sf::Color::White);
    finalScoreText.setOutlineColor(sf::Color::Red);
    finalScoreText.setOutlineThickness(3);
    finalScoreText.setPosition(
        window.getSize().x / 2 - finalScoreText.getGlobalBounds().width / 2,
        overlayBox.getPosition().y + 20);

    // Score Display Text
    sf::Text scoreText;
    scoreText.setFont(font);
    scoreText.setString("Your Final Score: " + std::to_string(score));
    scoreText.setCharacterSize(35);
    scoreText.setFillColor(sf::Color::Yellow);
    scoreText.setPosition(
        window.getSize().x / 2 - scoreText.getGlobalBounds().width / 2,
        finalScoreText.getPosition().y + 80);

    // Time Taken Text
    sf::Text timeText;
    timeText.setFont(font);
    timeText.setString("Time Taken: " + std::to_string((int)elapsedTime.asSeconds()) + "s");
    timeText.setCharacterSize(30);
    timeText.setFillColor(sf::Color::Cyan);
    timeText.setPosition(
        window.getSize().x / 2 - timeText.getGlobalBounds().width / 2,
        scoreText.getPosition().y + 50);

    // Thank You Message
    sf::Text thankYouText;
    thankYouText.setFont(font);
    thankYouText.setString("THANK YOU FOR PLAYING!");
    thankYouText.setCharacterSize(40);
    thankYouText.setFillColor(sf::Color::Green);
    thankYouText.setPosition(
        window.getSize().x / 2 - thankYouText.getGlobalBounds().width / 2,
        timeText.getPosition().y + 60);

    // Show Graph Button
    sf::RectangleShape showGraphButton(sf::Vector2f(250, 60));
    showGraphButton.setFillColor(sf::Color(0, 128, 255));
    showGraphButton.setPosition(window.getSize().x / 2 - showGraphButton.getSize().x / 2,
        thankYouText.getPosition().y + 80);
    sf::Text showGraphText;
    showGraphText.setFont(font);
    showGraphText.setString("Show Graph");
    showGraphText.setCharacterSize(30);
    showGraphText.setFillColor(sf::Color::White);
    showGraphText.setPosition(window.getSize().x / 2 - showGraphText.getGlobalBounds().width / 2,
        showGraphButton.getPosition().y + 15);

    // Restart Game Button
    sf::RectangleShape restartButton(sf::Vector2f(250, 60));
    restartButton.setFillColor(sf::Color(0, 128, 255));
    restartButton.setPosition(window.getSize().x / 2 - restartButton.getSize().x / 2,
        showGraphButton.getPosition().y + 80);
    sf::Text restartText;
    restartText.setFont(font);
    restartText.setString("Restart Game");
    restartText.setCharacterSize(30);
    restartText.setFillColor(sf::Color::White);
    restartText.setPosition(window.getSize().x / 2 - restartText.getGlobalBounds().width / 2,
        restartButton.getPosition().y + 15);

    // Exit Instruction Text
    sf::Text exitText;
    exitText.setFont(font);
    exitText.setString("Press any key to exit...");
    exitText.setCharacterSize(25);
    exitText.setFillColor(sf::Color::White);
    exitText.setPosition(
        window.getSize().x / 2 - exitText.getGlobalBounds().width / 2,
        restartButton.getPosition().y + restartButton.getSize().y + 20); // Position below the Restart button

    // Loop to handle the event and display
    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
            }
            if (event.type == sf::Event::KeyPressed) {
                return; // Exit on key press
            }
            if (event.type == sf::Event::MouseButtonPressed) {
                if (showGraphButton.getGlobalBounds().contains(window.mapPixelToCoords(sf::Mouse::getPosition(window)))) {
                    auto data = readGameData("game_data.txt");
                    if (!data.empty()) {
                        sf::RenderWindow graphWindow(sf::VideoMode(800, 600), "Player Scores Graph");
                        while (graphWindow.isOpen()) {
                            sf::Event graphEvent;
                            while (graphWindow.pollEvent(graphEvent)) {
                                if (graphEvent.type == sf::Event::Closed) {
                                    graphWindow.close();
                                }
                            }
                            graphWindow.clear();
                            drawGraph(data, graphWindow);
                            graphWindow.display();
                        }
                    }
                    else {
                        cout << "No data to display!" << endl;
                    }
                }
                if (restartButton.getGlobalBounds().contains(window.mapPixelToCoords(sf::Mouse::getPosition(window)))) {
                    restartGame(window, snakeSpeed, playerName); // Call restartGame to go back to difficulty selection
                }
            }
        }

        // Render the Game Over screen
        window.clear();
        window.draw(backgroundSprite);
        window.draw(overlayBox);       // Draw overlay box
        window.draw(finalScoreText);  // Draw "GAME OVER" text
        window.draw(scoreText);       // Draw score text
        window.draw(timeText);        // Draw time taken text
        window.draw(thankYouText);    // Draw thank you message
        window.draw(showGraphButton);  // Draw show graph button
        window.draw(showGraphText);    // Draw show graph button text
        window.draw(restartButton);    // Draw restart button
        window.draw(restartText);      // Draw restart button text
        window.draw(exitText);        // Draw exit instruction
        window.display();
    }
}
void showUsernameInputScreen(sf::RenderWindow& window, std::string& playerName) {
    // Load resources
    sf::Font font;
    if (!font.loadFromFile("KOMIKAX_.ttf")) {
        std::cout << "Could not load font!" << std::endl;
        return;
    }

    sf::Texture backgroundTexture;
    if (!backgroundTexture.loadFromFile("loginn.jpg")) {
        std::cout << "Could not load background image!" << std::endl;
        return;
    }
    sf::Sprite backgroundSprite(backgroundTexture);

    // Main Box and Shadow
    sf::RectangleShape shadowBox(sf::Vector2f(500, 400));
    shadowBox.setFillColor(sf::Color(50, 50, 50, 150)); // Shadow color
    shadowBox.setPosition(window.getSize().x / 2 - shadowBox.getSize().x / 2 + 5, 110); // Slightly offset for shadow
    sf::RectangleShape mainBox(sf::Vector2f(500, 400));
    mainBox.setFillColor(sf::Color::Black);
    mainBox.setPosition(window.getSize().x / 2 - mainBox.getSize().x / 2, 100); // Centered horizontally
    // Title Text with 3D Effect
    sf::Text titleText;
    titleText.setFont(font);
    titleText.setString("ENTER PLAYER NAME");
    titleText.setCharacterSize(40);
    titleText.setFillColor(sf::Color::White);
    titleText.setStyle(sf::Text::Bold);
    titleText.setPosition(window.getSize().x / 2 - titleText.getGlobalBounds().width / 2, 130);

    sf::Text titleShadow(titleText);
    titleShadow.setFillColor(sf::Color(50, 50, 50, 200));
    titleShadow.setPosition(titleText.getPosition().x + 3, titleText.getPosition().y + 3);
    // Input Box
    sf::RectangleShape inputBox(sf::Vector2f(400, 50));
    inputBox.setFillColor(sf::Color(30, 30, 30));
    inputBox.setOutlineColor(sf::Color(0, 128, 255));
    inputBox.setOutlineThickness(2);
    inputBox.setPosition(window.getSize().x / 2 - inputBox.getSize().x / 2, 200);
    sf::Text inputText;
    inputText.setFont(font);
    inputText.setCharacterSize(30);
    inputText.setFillColor(sf::Color::White);
    inputText.setPosition(inputBox.getPosition().x + 10, inputBox.getPosition().y + 10);
    // Start Button
    sf::RectangleShape startButton(sf::Vector2f(250, 60));
    startButton.setFillColor(sf::Color(0, 128, 255));
    startButton.setPosition(window.getSize().x / 2 - startButton.getSize().x / 2, 300);
    sf::Text buttonText;
    buttonText.setFont(font);
    buttonText.setString("Start Game");
    buttonText.setCharacterSize(30);
    buttonText.setFillColor(sf::Color::White);
    buttonText.setPosition(window.getSize().x / 2 - buttonText.getGlobalBounds().width / 2, 310);
    // Error Message
    sf::Text errorMessage;
    errorMessage.setFont(font);
    errorMessage.setString("Please enter your name first!");
    errorMessage.setCharacterSize(20);
    errorMessage.setFillColor(sf::Color::Red);
    errorMessage.setPosition(window.getSize().x / 2 - errorMessage.getGlobalBounds().width / 2, 370);
    bool gameStarted = false;
    bool showErrorMessage = false; // Flag to control error message visibility
    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
            }
            if (event.type == sf::Event::TextEntered) {
                if (std::isalnum(event.text.unicode)) {
                    playerName += static_cast<char>(event.text.unicode);
                }
            }
            if (event.type == sf::Event::KeyPressed) {
                if (event.key.code == sf::Keyboard::Backspace && !playerName.empty()) {
                    playerName.pop_back();
                }
            }
            if (event.type == sf::Event::MouseButtonPressed &&
                startButton.getGlobalBounds().contains(window.mapPixelToCoords(sf::Mouse::getPosition(window)))) {
                if (playerName.empty()) {
                    showErrorMessage = true; // Show error message if name is empty
                }
                else {
                    gameStarted = true; // Start the game if name is provided
                    showErrorMessage = false; // Hide error message
                }
            }
        }
        // Button Hover Effect
        if (startButton.getGlobalBounds().contains(window.mapPixelToCoords(sf::Mouse::getPosition(window)))) {
            startButton.setFillColor(sf::Color(0, 150, 255));
        }
        else {
            startButton.setFillColor(sf::Color(0, 128, 255));
        }
        inputText.setString(playerName);
        // Rendering
        window.clear();
        window.draw(backgroundSprite);
        window.draw(shadowBox); // Shadow for 3D effect
        window.draw(mainBox);   // Main box
        window.draw(titleShadow); // Text shadow
        window.draw(titleText); // Main text
        window.draw(inputBox);
        window.draw(inputText);
        window.draw(startButton);
        window.draw(buttonText);
        if (showErrorMessage) {
            window.draw(errorMessage); // Draw error message if the flag is true
        }
        window.display();

        if (gameStarted) {
            return; // Start the game
        }
    }
}
void saveGameData(const std::string& playerName, int score, float time) {
    ofstream outFile("game_data.txt", ios::app); // Open the file in append mode

    if (!outFile) {
        cout << "Error opening file!" << endl;
        return;
    }

    outFile << "Player: " << playerName << ", Score: " << score << ", Time: " << time << " seconds\n";
    outFile.close(); // Close the file after writing
}
struct Obstacle {
    sf::RectangleShape shape;
    sf::Texture texture;
    Obstacle(int blockSize) {
        shape.setSize(sf::Vector2f(blockSize, blockSize));
        shape.setFillColor(sf::Color::Black);
        if (texture.loadFromFile("background.jpg")) {
            shape.setTexture(&texture);
        }
        else {
            cout << "Could not load texture for obstacle!" << std::endl;
        }

    }
};
// Function to create obstacles
vector<Obstacle> createObstacles(int numObstacles, int blockSize) {
    vector<Obstacle> obstacles;
    for (int i = 0; i < numObstacles; i++) {
        Obstacle obstacle(blockSize);
        obstacle.shape.setPosition(rand() % 750, rand() % 550);
        obstacles.push_back(obstacle);
    }
    return obstacles;
}
// Function to draw obstacles
void drawObstacles(sf::RenderWindow& window, vector<Obstacle>& obstacles) {
    for (auto& obstacle : obstacles) {
        window.draw(obstacle.shape);
    }
}
// Function to check collision with obstacles
bool checkCollisionWithObstacles(Snake& snake, vector<Obstacle>& obstacles) {
    for (auto& obstacle : obstacles) {
        if (snake.getHeadPosition().x < obstacle.shape.getPosition().x + obstacle.shape.getSize().x &&
            snake.getHeadPosition().x + 20 > obstacle.shape.getPosition().x &&
            snake.getHeadPosition().y < obstacle.shape.getPosition().y + obstacle.shape.getSize().y &&
            snake.getHeadPosition().y + 20 > obstacle.shape.getPosition().y) {
            return true;
        }
    }
    return false;
}
int main() {
    sf::Music backgroundMusic;
    if (!backgroundMusic.openFromFile("bg music.mp3")) {
        cout << "Could not load background music!" << endl;
    }
    backgroundMusic.setLoop(true);
    backgroundMusic.play();
    srand(static_cast<unsigned int>(time(0))); // Seed for random number generation
    sf::RenderWindow window(sf::VideoMode(800, 600), "Snake Game");
    window.setFramerateLimit(15); // Game speed (change if needed
    sf::Texture backgroundTexture;
    if (!backgroundTexture.loadFromFile("bg.jpeg")) {
        cout << "Could not load background image!" << endl;
        return -1;
    }
    sf::Sprite gameBackgroundSprite(backgroundTexture);
    // Initialize font and score text
    sf::Font font;
    if (!font.loadFromFile("KOMIKAX_.ttf")) {
        cout << "Could not load font!" << endl;
        return -1;
    }
    showWelcomeScreen(window); // Show welcome screen
    showGameRules(window); // Show game rules
    showIntroAnimation(window); // Show intro animation
    showUsernameInputScreen(window, playerName); // Show username input
    sf::Text playerNameText;
    playerNameText.setFont(font);
    playerNameText.setString("Player: " + playerName);
    playerNameText.setCharacterSize(25);
    playerNameText.setFillColor(sf::Color::White);
    playerNameText.setPosition(10, 70); // Position the name display
    // Game settings and difficulty
    int snakeSpeed = 200; // Default speed
    showDifficultySelection(window, snakeSpeed); // Show difficulty selection
    int numObstacles = 0;
    int blockSize = 0;
    if (snakeSpeed == 100) { // Easy
        numObstacles = 8;
        blockSize = 20;
    }
    else if (snakeSpeed == 75) { // Medium
        numObstacles = 15;
        blockSize = 20;
    }
    else if (snakeSpeed == 50) { // Hard
        numObstacles = 20;
        blockSize = 20;
    }
    vector<Obstacle> obstacles = createObstacles(numObstacles, blockSize);
    sf::SoundBuffer eatSoundBuffer; // Buffer for eating sound
    sf::Sound eatSound; // Sound for eating food
    sf::SoundBuffer gameOverSoundBuffer; // Buffer for game over sound
    sf::Sound gameOverSound; // Sound for game over
    // Create snake and food objects
    Snake snake(20); // Create a snake with block size of 20
    Food food(20);    // Assume Food class is already defined
    SpecialFood specialFood; // Create the special food object
    sf::Clock gameClock;
    sf::Time elapsedTime;
    sf::Time lastUpdate = sf::Time::Zero; // Time since the last snake movement
    int score = 0; // Initialize score
    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
            }
            if (event.type == sf::Event::KeyPressed) {
                if (event.key.code == sf::Keyboard::Left) {
                    snake.setDirection(LEFT);
                }
                if (event.key.code == sf::Keyboard::Right) {
                    snake.setDirection(RIGHT);
                }
                if (event.key.code == sf::Keyboard::Up) {
                    snake.setDirection(UP);
                }
                if (event.key.code == sf::Keyboard::Down) {
                    snake.setDirection(DOWN);
                }
            }
        }
        if (!eatSoundBuffer.loadFromFile("snake eating.wav")) {
            cout << "Could not load eat sound!" << endl;
        }
        eatSound.setBuffer(eatSoundBuffer);
        if (!gameOverSoundBuffer.loadFromFile("game over.wav")) {
            cout << "Could not load game over sound!" << endl;
        }
        gameOverSound.setBuffer(gameOverSoundBuffer);
        // Check for snake collision with regular food
        if (snake.getHeadPosition().x == food.getFoodSprite().getPosition().x &&
            snake.getHeadPosition().y == food.getFoodSprite().getPosition().y) {
            snake.growSnake(); // Grow the snake
            food.spawn(); // Spawn new food
            score++;
            eatSound.play();
        }
        // Check if snake eats the special food
        if (snake.getHeadPosition().x == specialFood.sprite.getPosition().x &&
            snake.getHeadPosition().y == specialFood.sprite.getPosition().y && specialFood.isActive) {
            score += 10; // Increase score by 10
            eatSound.play();
            specialFood.isActive = false; // Deactivate special food after being eaten
        }
        if (snake.checkCollision() || checkCollisionWithObstacles(snake, obstacles)) {
            backgroundMusic.stop();
            gameOverSound.play(); // Play game over sound
            cout << "Game Over!" << endl;
            showFinalScore(window, score, elapsedTime, snakeSpeed, playerName);
            saveGameData(playerName, score, elapsedTime.asSeconds());
            window.close();
        }
        if (gameClock.getElapsedTime() - lastUpdate > sf::milliseconds(snakeSpeed)) {
            snake.move();  // Move the snake
            lastUpdate = gameClock.getElapsedTime();  // Update last update time
        }
        // Randomly spawn special food with a small chance
        if (!specialFood.isActive && rand() % 100 == 0) { // 1 in 300 chance every frame
            specialFood.spawn();
        }
        // Update the special food's state (e.g., timer)
        specialFood.update();
        // Update the timer
        elapsedTime = gameClock.getElapsedTime();
        // Draw everything
        window.clear();
        window.draw(gameBackgroundSprite); // Draw the background
        snake.draw(window); // Draw the snake
        window.draw(food.getFoodSprite()); // Draw regular food
        specialFood.draw(window); // Draw special food (if active)
        drawObstacles(window, obstacles);
        // Draw score and timer
        sf::Text scoreText;
        scoreText.setFont(font);
        scoreText.setString("Score: " + to_string(score));
        scoreText.setCharacterSize(25);
        scoreText.setFillColor(sf::Color::Black);
        scoreText.setPosition(10, 10); // Position score at the top left corner
        sf::Text timerText;
        timerText.setFont(font);
        timerText.setString("Time: " + to_string((int)elapsedTime.asSeconds()) + "s");
        timerText.setCharacterSize(25);
        timerText.setFillColor(sf::Color::Black);
        timerText.setPosition(10, 40); // Position timer below the score
        window.draw(scoreText); // Draw score text
        window.draw(timerText); // Draw timer text
        window.display(); // Display everything
    }
    return 0;
}