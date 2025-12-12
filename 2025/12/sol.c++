#include <iostream>
#include <fstream>
#include <vector>

constexpr int SHAPE_MAX = 3;
constexpr int SHAPE_COUNT = 6;

using Shape = bool[SHAPE_MAX][SHAPE_MAX];

struct Region {
	int width;
	int height;
	int counts[SHAPE_COUNT];
};

int main(int argc, char **argv) {
	std::vector<Shape> shapes;
	std::string line;
	int sizes[SHAPE_COUNT];
	for(int i=0; i<SHAPE_COUNT; i++) {
		int x;
		std::cin >> x;
		std::cin.get(); // eats colon
		Shape shape;
		sizes[i] = 0;
		if (x != i) {
			throw(std::make_pair(x, i));
		}
		for (int h=0; h<SHAPE_MAX; h++) {
			std::cin >> line;
			for (int w=0; w<SHAPE_MAX; w++) {
				sizes[i] += shape[h][w] = line[w] == '#';
			}
		}
	}
	int ok = 0;
	while(true) {
		if ((std::cin.rdstate() & std::ifstream::eofbit) != 0) {
			break;
		}
		int w;
		int h;
		std::cin >> w;
		std::cin.get(); // Eat x
		std::cin >> h;
		std::cin.get(); // Eat :
		int area = w * h;
		int max_covered = 0;
		int min_covered = 0;
		for(int j=0; j<SHAPE_COUNT; j++) {
			int count;
			std::cin >> count >> std::ws;
			max_covered += 9 * count;
			min_covered += sizes[j] * count;
		}
		if (area - min_covered < 0) {
			// Definitely does NOT fit
		} else if ((w / 3) * 3 * (h / 3) * 3 - max_covered >= 0) {
			// Definitely DOES fit
			ok++;
		} else {
			std::cout << "DO NOT KNOW " << w << " " << h << " min " << min_covered << " max " << max_covered << std::endl;
		}
	}
	std::cout << ok << std::endl;
}
