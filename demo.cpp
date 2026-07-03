#include<iostream>
#include<raylib.h>
#include<fstream>
using namespace std;

struct PlayerData         //user-defined data type(record)
{
    char name[50] = { '\0' };     // Name of the player with max 50 alphabetes
    int score = 0;              // Score of the player
};

// Function to load scores from the file
void LoadScores(PlayerData Data[], int& datalist_count)  //array of datatype playerdata...datacount must be 10
{
    ifstream file("highscores.txt");   //readdata
    if (file.is_open())
    {
        datalist_count = 0;
        while (file >> Data[datalist_count].name >> Data[datalist_count].score) //loop will terminate when entire data from file is stored in data array
        {
            datalist_count++;
            if (datalist_count >= 10)
                break; // Limit to top 10 scores
        }
        file.close();
    }
}

// Function to save scores to the file
void SaveScores(PlayerData Data[], int datalist_count)
{
    ofstream file("highscores.txt");
    if (file.is_open())
    {
        for (int i = 0; i < datalist_count; i++)
        {
            file << Data[i].name << " " << Data[i].score << endl;  //write in file
        }
        file.close();
    }
}

// Function to add a new score to the leaderboard
void AddScore(PlayerData Data[], int& datalist_count, char playername[], int playerscore)
{
    // Check if the player already exists
    bool playerfound = false;
    for (int i = 0; i < datalist_count; i++)
    {
        if (strcmp(Data[i].name, playername) == 0)   //returns 0 if same
        {
            // If the player is found with same name, update their score only if the new score is greater
            if (playerscore > Data[i].score)
            {
                Data[i].score = playerscore;  // Update score
            }
            playerfound = true;
            break;
        }
    }

    if (!playerfound)
    {
        // If the player does not exist and the array is not full
        if (datalist_count < 10)
        {
            // Insert the new score into the array
            PlayerData new_data;     //  type playerdata ka variable introduce
            strcpy_s(new_data.name, playername);
            new_data.score = playerscore;

            Data[datalist_count++] = new_data;  // Add the score to the array
        }
        else
        {
            // If the array is full, replace the lowest score if the new score is higher
            if (playerscore > Data[9].score)
            {
                PlayerData new_data;
                strcpy_s(new_data.name, playername);
                new_data.score = playerscore;

                Data[9] = new_data;  // Replace the lowest score
            }
        }
    }

    // Sort scores in descending order (highest score first)
    for (int i = 0; i < datalist_count - 1; i++)
    {
        for (int j = i + 1; j < datalist_count; j++)
        {
            if (Data[i].score < Data[j].score)
            {
                swap(Data[i], Data[j]);
            }
        }
    }

    // After sorting, ensure the array only contains the top 10 scores..//additional check
    if (datalist_count > 10)
    {
        datalist_count = 10;
    }
}

int main()
{
    cout << "Starting the Game!" << endl;

    const float screen_width = 1200;
    const float screen_height = 800;

    float ball_x_pos = screen_width / 2;
    float ball_y_pos = screen_height / 2;
    const int ball_radius = 15;
    float ball_x_speed = 8;
    float ball_y_speed = 8;
    Color ball_color = WHITE;

    const int paddle_height = 150;
    const int paddle_width = 25;
    float paddle_x_pos = 0;
    float paddle_y_pos = screen_height / 2 - paddle_height / 2;
    const float paddle_speed = 10;
    Color paddle_color = WHITE;

    int score = 0;   //score that is incrementing
    char playername[50] = "";  //array declared

    PlayerData Data[10];
    int scorecount = 0;

    // Load existing scores
    LoadScores(Data, scorecount);

    float score_fontsize = 80;
    float score_x_pos = screen_width / 2;
    float score_y_pos = 10;
    Color score_color = WHITE;

    bool gameover = 0;
    float gameover_fontsize = 50;
    float gameover_x_pos = screen_width / 2;
    float gameover_y_pos = screen_height / 2 - 200;
    Color gameover_color = WHITE;

    bool gamestarted = 0;
    float gamestarted_fontsize = 30;
    float gamestarted_x_pos = screen_width / 2;
    float gamestarted_y_pos = screen_height / 2 - 100;
    Color gamestarted_color = WHITE;


    float restart_fontsize = 40;
    float restart_x_pos = screen_width / 2;
    float restart_y_pos = screen_height / 2 + 250;
    Color restart_color = WHITE;


    float highscore_fontsize = 30;
    float highscore_x_pos = screen_width / 2;
    float highscore_y_pos = screen_height / 2 - 120;
    Color highscore_color = WHITE;

    int last_hit_time = 0;


    SetTargetFPS(60);  //60 frames per second

    InitWindow(screen_width, screen_height, "Single Player Pong Game");

    while (WindowShouldClose() == false)
    {
        BeginDrawing();


        ClearBackground(BLACK);

        if (!gamestarted && !gameover)
        {
           

            ClearBackground(BLACK);
            DrawText("Enter name to Start", gamestarted_x_pos - MeasureText("Press Enter to Start", gamestarted_fontsize) / 2, gamestarted_y_pos, gamestarted_fontsize, gamestarted_color);
            DrawRectangle(screen_width / 2 - 200, screen_height / 2 - 50, 400, 50, GRAY);
            DrawText(playername, (screen_width / 2) - MeasureText(playername, 30) / 2, screen_height / 2-45 , 30, WHITE);

            

            // Handle name input
            int key = GetCharPressed();
            while (key > 0) {
                if ((key >= 32) && (key <= 125) && (strlen(playername) < 49)) {
                    playername[strlen(playername)] = (char)key;
                    playername[strlen(playername) + 1] = '\0';
                }
                key = GetCharPressed();
            }

            // Allow backspace to edit name
            if (IsKeyPressed(KEY_BACKSPACE) && strlen(playername) > 0) {
                playername[strlen(playername) - 1] = '\0';
            }


            if (IsKeyPressed(KEY_ENTER) && strlen(playername) > 0)
            {
                gamestarted = 1;
            }
        }
        else if (gameover)
        {
            // Game over screen
            ClearBackground(BLACK);
            DrawText(TextFormat("Score: %i", score), score_x_pos - MeasureText(TextFormat("Score: %i", score), score_fontsize) / 2, score_y_pos, score_fontsize, score_color);
            DrawText("GAME OVER!", gameover_x_pos - MeasureText("GAME OVER!", gameover_fontsize) / 2, gameover_y_pos, gameover_fontsize, gameover_color);
            DrawText("Top 10 Scores:", highscore_x_pos - MeasureText("High Scores:", highscore_fontsize) / 2, highscore_y_pos, highscore_fontsize, highscore_color);

            // Display top 10 scores
            for (int i = 0; i < scorecount; i++) {
                char array[50];
                snprintf(array, 50, "%s - %d", Data[i].name, Data[i].score);  //array..datawali array se data leti hai
                DrawText(array, screen_width / 2 -MeasureText(array,20)/2, screen_height / 2 - 80 + (i * 30), 20, WHITE);
            }

            DrawText("enter R to restart", restart_x_pos - MeasureText("enter R to restart", restart_fontsize) / 2, restart_y_pos, restart_fontsize, restart_color);

              // Save the current score....//so that it considers current score as well
                AddScore(Data, scorecount, playername, score);//data store in array
                SaveScores(Data, scorecount);//file mei save

            if (IsKeyPressed(KEY_R))
            {
                // Save the current score
                AddScore(Data, scorecount, playername, score);
                SaveScores(Data, scorecount);

               

                // Reset game variables
                
                gamestarted = 0;
                gameover = 0;
                score = 0;
                ball_x_pos = screen_width / 2;
                ball_y_pos = screen_height / 2;
                ball_x_speed = 8;
                ball_y_speed = 8;
                paddle_y_pos = screen_height / 2 - paddle_height / 2;

                
            }

        }
        else if (gamestarted)
        {
            ClearBackground(BLACK);

            //ball's position updated with every frame based on ball speed
            ball_x_pos += ball_x_speed;
            ball_y_pos += ball_y_speed;

            //if ball hits top and bottom edges..ball bounces and starts moving in opp direction bec the vertical speed of ball is inverted
            if (ball_y_pos >= screen_height - ball_radius || ball_y_pos <= ball_radius)   //we consider ball radius bec we look at the center position of ball
            {
                ball_y_speed *= -1;
            }
            //if ball hits right edge,horizontal speed is iverted
            if (ball_x_pos >= screen_width - ball_radius)
            {
                ball_x_speed *= -1;
            }

            //paddle movement
            if (IsKeyDown(KEY_UP))
            {
                paddle_y_pos -= paddle_speed;  //when UP, paddles's Y position decreases
            }
            if (IsKeyDown(KEY_DOWN))
            {
                paddle_y_pos += paddle_speed;  //when down,Paddle's Y position increases
            }

            //boundary conditions
            if (paddle_y_pos <= 0)
            {
                paddle_y_pos = 0;   //paddle can not move above screen
            }
            if (paddle_y_pos + paddle_height >= screen_height) //paddle can not move below screen
            {
                paddle_y_pos = screen_height - paddle_height; 
            }

            //ball and paddle collison
            if (GetTime() - last_hit_time > 1)
            {
                if (CheckCollisionCircleRec(Vector2{ ball_x_pos, ball_y_pos }, ball_radius, Rectangle{ paddle_x_pos, paddle_y_pos, paddle_width, paddle_height })) //vector handles 2d position
                {
                    ball_x_speed *= -1;  //ball's horizontal position inverted
                    last_hit_time = GetTime();   //prevents repeated collisions
                    score++;
                }
            }


            //if ball touches left edge then gameover
            if (ball_x_pos <= ball_radius)
            {
                gameover = 1;
            }

            if (!gameover)
            {
                DrawCircle(ball_x_pos, ball_y_pos, ball_radius, ball_color);
                DrawRectangle(paddle_x_pos, paddle_y_pos, paddle_width, paddle_height, paddle_color);

                DrawText(TextFormat("Score: %i", score), score_x_pos - MeasureText(TextFormat("Score: %i", score), score_fontsize) / 2, score_y_pos, score_fontsize, score_color);
                //formats the string
            }
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}