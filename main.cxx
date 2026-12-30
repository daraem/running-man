#include <FL/Fl.H>
#include <FL/Fl_Window.H>
#include <FL/Fl_Grid.H>
#include <FL/Fl_Table.H>
#include <FL/Fl_Widget.H>
#include <FL/Fl_Choice.H>
#include <FL/fl_ask.H>
#include <FL/fl_draw.H>
#include <FL/Enumerations.H>
#include <FL/Fl_Button.H>

#include <utility>
#include <vector>
#include <string>

#define WIDTH 800
#define HEIGHT 580

#define ROWS 30
#define COLS 80

int state;

class ATable : public Fl_Table {
	std::string data[ROWS][COLS];

	protected:
		int row_height = HEIGHT/ROWS;
		int col_width = WIDTH/COLS;

		int curr_col;
		int curr_row;

		int start_col;
		int start_row;

		int hover_row = -1;
		int hover_col = -1;
		int arrow_draw = -1;

		std::pair<int, int>arrow_start;

		std::vector<std::pair<int, int>>arrow_data;

		void table_callback();
		static void event_callback(Fl_Widget* w, void* p) {
			((ATable*)p)->table_callback();
		}

		int handle(int event) FL_OVERRIDE {
			int x = Fl::event_x();
			int y = Fl::event_y();

			int c = x/col_width;
			int r = y/row_height;

			switch(event) {
				case FL_ENTER:
					return 1;
				case FL_MOVE: 
					if(arrow_draw == 0) {
						if(hover_row == r && hover_col == c) return 1;
						hover_row = r;
						hover_col = c;
						arrow_data.push_back(std::make_pair(r-1,c-1));
					}
					return 1;
				case FL_LEAVE:
					return 1;
				default:
					return Fl_Table::handle(event);
			}
		}

		void manage_box(int r, int c) {
			if(arrow_draw == -1) {
				arrow_draw = 0;
				arrow_start = {r, c};
			} else {
				arrow_draw = -1;
				int x1 = arrow_start.second; int x2 = c;
				int y1 = arrow_start.first; int y2 = r;
			
				if(x1 > x2) std::swap(x1,x2);
				if(y1 > y2) std::swap(y1,y2);

				edit_cell((char*)"┏", y1, x1);
				edit_cell((char*)"┗", y2, x1);
				edit_cell((char*)"┓", y1, x2);
				edit_cell((char*)"┛", y2, x2);

				for(int i = x1+1; i<x2; i++) {
					edit_cell((char*)"━", y1, i);
					edit_cell((char*)"━", y2, i);
				}

				for(int i = y1+1; i<y2; i++) {
					edit_cell((char*)"┃", i, x1);
					edit_cell((char*)"┃", i, x2);
				}

			}
		}

		void manage_arrow(int r, int c) {
			if(arrow_draw == -1) {
				arrow_draw = 0;
				arrow_start = {r, c};
			} else {
				arrow_draw = -1;
				int x1 = arrow_start.second; int x2 = c;
				int y1 = arrow_start.first; int y2 = r;

				if(x1 <= x2) {
					for(int i = x1; i<x2; i++) edit_cell((char*)"━", y2, i);
				} else {
					for(int i = x1; i>x2; i--) edit_cell((char*)"━", y2, i);
				}

				if(y1 < y2) {
					for(int i = y1; i<y2; i++) edit_cell((char*)"┃", i, x1);
				} else {
					for(int i = y1; i>y2; i--) edit_cell((char*)"┃", i, x1);
				}

				int dx = x2 - x1;
				int dy = y2 - y1;
				if(dy > 0 && dx == 0) edit_cell((char*)"⮟", r, c);
				if(dy < 0 && dx == 0) edit_cell((char*)"⮝", r, c);
			
				if(dx > 0) edit_cell((char*)"➤", r, c);
				if(dx < 0) edit_cell((char*)"⮜", r, c);

				if(dx > 0 && dy != 0) edit_cell((char*)"┗", y2, x1);
				if(dx < 0 && dy != 0) edit_cell((char*)"┛", y2, x1);
				if(dx < 0 && dy < 0) edit_cell((char*)"┓", y2, x1);
			}
		}

		void draw_cell(TableContext context, int ROW=0, int COL=0, int X=0, int Y=0, int W=0, int H=0) FL_OVERRIDE {
			char s[10];
			switch(context) {
				case CONTEXT_CELL: {
				    fl_push_clip(X,Y,W,H);
					fl_color(FL_WHITE); fl_rectf(X,Y,W,H);
					sprintf(s,"%s",data[ROW][COL].c_str());
					fl_color(FL_GRAY0); fl_draw(s, X,Y,W,H, FL_ALIGN_CENTER);
					fl_color(color()); fl_rect(X,Y,W,H);
				    fl_pop_clip();
				    break;
				}
				default:
					return;
			}
		}
	public:
		void start_edit(int row, int col) {
			start_row = row;
			start_col = col;

			curr_row = row;
			curr_col = col;
		}

		void edit_cell(char* c, int row, int col) {
			char s[10];
			data[row][col] = c;

			int X, Y, W, H;
			find_cell(CONTEXT_CELL, row, col, X, Y, W, H);			

			fl_push_clip(X,Y,W,H);
			fl_color(FL_WHITE); fl_rectf(X,Y,W,H);
			sprintf(s,"%s",data[row][col].c_str());
			fl_color(FL_GRAY0); fl_draw(s, X,Y,W,H, FL_ALIGN_CENTER);
			fl_color(color()); fl_rect(X,Y,W,H);
			fl_pop_clip();
		}

		ATable(int X, int Y, int W, int H, const char *L = 0) : Fl_Table(X, Y, W, H, L) {  
			fl_font(FL_SCREEN, col_width + 2);
			callback(&event_callback, (void*)this);
			when(FL_WHEN_NOT_CHANGED|when());
			box(FL_NO_BOX);
			table_box(FL_NO_BOX);
			scrollbar_size(0);

			rows(ROWS);
			row_height_all(row_height);
			row_resize(0);
			cols(COLS);
			col_width_all(col_width);
			col_resize(0);
			end();
		}
		~ATable() {}
};

void ATable::table_callback() {
	int col = callback_col();
	int row = callback_row();
	TableContext c = callback_context();
	char s[10];

	switch(state) {
		case 0:
			switch(c) {
				case CONTEXT_CELL:
					switch(Fl::event()) {
					case FL_PUSH:
						start_edit(row, col);
						take_focus();
						break;
					case FL_KEYBOARD:
						int key = Fl::event_key();

						if(key == FL_Enter) {
							curr_col = start_col;
							curr_row++;
							break;
						} else if (key == FL_BackSpace) {
							if(curr_col <= start_col) break;
							curr_col--;
							edit_cell((char*)"", curr_row, curr_col);
							break;
						}
						edit_cell((char*)&key, curr_row, curr_col);
						curr_col++;
						break;
					}
					break;
				default:
					return;
			}
			break;
		case 1:
			switch(c) {
				case CONTEXT_CELL:
					switch(Fl::event()) {
						case FL_PUSH:
							manage_arrow(row, col);
							break;
					}
				default:
					return;
			}
			break;
		case 2:
			switch(c) {
				case CONTEXT_CELL:
					switch(Fl::event()) {
						case FL_PUSH:
							manage_box(row, col);
							break;
					}
			}
	}
}

void button_callback_text(Fl_Widget* w, void* p) {
	state = 0;
}

void button_callback_arrow(Fl_Widget* w, void* p) {
	state = 1;
}

void button_callback_box(Fl_Widget* w, void* p) {
	state = 2;
}

int main() {
	state = 0;

	Fl_Window* win = new Fl_Window(WIDTH, HEIGHT);

	Fl_Button* button_text = new Fl_Button(0, 0, 40, 20, "🯇");
	Fl_Button* button_arrow = new Fl_Button(50, 0, 40, 20, "🯈");
	Fl_Button* button_box = new Fl_Button(100, 0, 40, 20, "🮲🮳");

	button_arrow->when(FL_WHEN_NOT_CHANGED|button_arrow->when());
	button_arrow->callback(button_callback_arrow);

	button_text->when(FL_WHEN_NOT_CHANGED|button_text->when());
	button_text->callback(button_callback_text);

	button_box->when(FL_WHEN_NOT_CHANGED|button_box->when());
	button_box->callback(button_callback_box);

	ATable* table = new ATable(0, 20, WIDTH, HEIGHT);
	win->end();
	win->show();

	return Fl::run();
}
