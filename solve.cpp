#include <header.hpp>

void print_game(const std::vector<std::vector<int>>& grid, const std::vector<Point>& snake) {
    printf("\033[2J\033[H");
    for (int i = 0; i < grid.size(); i++) {
        for (int j = 0; j < grid[0].size(); j++) {
            int snake_index = -1;
            for (size_t k = 0; k < snake.size(); ++k) {
                if (snake[k].r == i && snake[k].c == j) {
                    snake_index = k;
                    break;
                }
            }
            if (snake_index != -1) {

		int gradient_scale = (200) / (snake.size());
                if (snake_index == 0) {
			printRGB(50, 255, 50, "@");
                } else {
			printRGB(50 + gradient_scale * snake_index,
				255,
				50 + gradient_scale * snake_index,
				"S");
                }
            } else {
                switch(grid[i][j]) {
                    case 0:
                        printf(" "); 
                        break;
                    case 2:
                        printf("\033[90m#\033[0m"); 
                        break;
                    case 3:
                        printf("\033[1;93mO\033[0m"); 
                        break;
                    case 4:
                        printf("\033[1;91m$\033[0m"); 
                        break;
                    default: 
                        printf("?"); 
                        break;
                }
            }
        }
        printf("\n");
    }
    printf("Controls: W A S D | Q to Quit\n");
}

Point init_game(std::vector<std::vector<int>>& grid, std::vector<Point>& snake) {
    grid = {
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,11,12,13,0,0,0,0,0,0,0,0,0,3,0,0},
        {0,0,0,0,0,2,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,4,0,4,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,4,0,4,0,4,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,4,0,4,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,4,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
    };

    std::vector<std::pair<int, Point>> temp_snake;

    for (int i = 0; i < grid.size(); i++) {
        for (int j = 0; j < grid[0].size(); j++) {
            if (grid[i][j] > 10) {
                temp_snake.push_back({grid[i][j], {i, j}});
                grid[i][j] = 0;
            }
        }
    }

    std::sort(temp_snake.begin(), temp_snake.end(), [](const auto& a, const auto& b) {
        return a.first > b.first;
    });

    for (const auto& item : temp_snake) {
        snake.push_back(item.second);
    }
    
    if (snake.empty()) return {0, 0};
    return snake[0];
}

bool apply_gravity(const std::vector<std::vector<int>>& grid, std::vector<Point>& snake) {
    while (true) {
        bool supported = false;
        
        for (const auto& segment : snake) {
            int below_r = segment.r + 1;
            int below_c = segment.c;

            if (below_r >= grid.size()) continue; 

            if (grid[below_r][below_c] == WALL || grid[below_r][below_c] == APPLE || grid[below_r][below_c] == EXIT) {
                supported = true;
                break;
            }
        }

        if (supported) return true;

        for (auto& segment : snake) {
            segment.r += 1;
            if (segment.r >= grid.size()) return false;
        }

	print_game(grid, snake);
    }
}

int process_move(char input, std::vector<std::vector<int>>& grid, std::vector<Point>& snake) {
    if (input != 'w' && input != 'a' && input != 's' && input != 'd') return 0;

    int dr = 0, dc = 0;
    if (input == 'w') dr = -1;
    else if (input == 's') dr = 1;
    else if (input == 'a') dc = -1;
    else if (input == 'd') dc = 1;

    Point new_head = {snake[0].r + dr, snake[0].c + dc};

    if (new_head.r < 0 || new_head.r >= grid.size() || 
        new_head.c < 0 || new_head.c >= grid[0].size()) return 0;

    auto it = std::find(snake.begin(), snake.end(), new_head);
    if (grid[new_head.r][new_head.c] == WALL ||
	it != snake.end()) return 0;

    bool eating_apple = (grid[new_head.r][new_head.c] == APPLE);
    
    size_t check_len = eating_apple ? snake.size() : snake.size() - 1;
    for (size_t i = 0; i < check_len; i++) {
        if (snake[i] == new_head) return 0;
    }

    snake.insert(snake.begin(), new_head);
    
    if (eating_apple) {
        grid[new_head.r][new_head.c] = 0;
    } else {
        snake.pop_back();
    }

    if (grid[new_head.r][new_head.c] == EXIT) return 1;

    if (!apply_gravity(grid, snake)) return -1;

    return 0;
}

int main() {
    std::vector<std::vector<int>> grid;
    std::vector<Point> snake;

    init_game(grid, snake);
    print_game(grid, snake);

    if (!apply_gravity(grid, snake)) {
	assert(false);
        return 0;
    }

    while (true) {
        char key = getch_(0);
        if (key == 'q') break;

        int status = process_move(key, grid, snake);
        
        print_game(grid, snake);

        if (status == 1) {
            break;
        } else if (status == -1) {
            break;
        }
    }
    return 0;
}
