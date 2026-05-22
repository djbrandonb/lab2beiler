#include <allegro5\allegro.h>
#include <allegro5\allegro_primitives.h>
#include <allegro5\allegro_native_dialog.h>

int main(void) {

	/* Initializes the display pointer. */
	ALLEGRO_DISPLAY* Screen = NULL;

	/* Error message will print and program will terminate if Allegro failed to initialize. */
	if (!al_init()) {
		al_show_native_message_box(NULL, "Error!", "Allegro has failed to initialize.", 0, 0, ALLEGRO_MESSAGEBOX_ERROR);
		return -1;
	}
	/* Sets the width and height of the display. */
	int width = 800, height = 600;
	/* Creates a screen with the assigned width and height. */
	Screen = al_create_display(width, height);
	/* Error message will print and program will terminate if the display is not created. */
	if (Screen == NULL) {
		al_show_native_message_box(Screen, "Error!", "Failed to create the display.", 0, 0, ALLEGRO_MESSAGEBOX_ERROR);
		return -1;
	}

	/* Condition of whether the display is finished being interacted with is initialized to false. */
	bool done = false;
	/* Sets the pointer at the center of the program. */
	int pos_x = width / 2;
	int pos_y = height / 2;

	/* Initializes the event queue. */
	ALLEGRO_EVENT_QUEUE* event_queue = NULL;
	/* Event created. */
	ALLEGRO_EVENT ev;

	/* Primitives add-on is initialized. */
	al_init_primitives_addon();
	/* Installs the Allegro keyboard. */
	al_install_keyboard();

	/* Event queue is created. */
	event_queue = al_create_event_queue();

	al_register_event_source(event_queue, al_get_keyboard_event_source());

	/* Simulation loop. */
	while (!done)
	{

		/* Adds event to the queue. */
		al_wait_for_event(event_queue, &ev);

		if (ev.type == ALLEGRO_EVENT_KEY_DOWN)	// Look for keyboard events
		{
			switch (ev.keyboard.keycode)
			{
			case ALLEGRO_KEY_UP:	// Moves the square up
				pos_y -= 10;
				break;
			case ALLEGRO_KEY_DOWN:	// Moves the square down
				pos_y += 10;
				break;
			case ALLEGRO_KEY_RIGHT:	// Moves the square to the right
				pos_x += 10;
				break;
			case ALLEGRO_KEY_LEFT:	// Moves the square to the left
				pos_x -= 10;
				break;
			case ALLEGRO_KEY_U:		// Moves the square diagonally to the upper left 
				pos_x -= 10;
				pos_y -= 10;
				break;
			case ALLEGRO_KEY_D:		// Moves the square diagonally to the lower right
				pos_x += 10;
				pos_y += 10;
				break;
			case ALLEGRO_KEY_R:		// Moves the square diagonally to the upper right
				pos_x += 10;
				pos_y -= 10;
				break;
			case ALLEGRO_KEY_L:		// Moves the square diagonally to the lower left
				pos_x -= 10;
				pos_y += 10;
				break;
			}
		}
		else if (ev.type == ALLEGRO_EVENT_KEY_UP)	// Key release ignored
		{
			/* Simulation terminates when Esc key is hit. */
			if (ev.keyboard.keycode == ALLEGRO_KEY_ESCAPE)
				done = true;
		}

		/* Creates a magenta square primitive. */
		al_draw_filled_rectangle(pos_x, pos_y, pos_x + 30, pos_y + 30, al_map_rgb(255, 0, 255));
		/* Initializes the display. */
		al_flip_display();
		/* Sets the screen's background color to black. */
		al_clear_to_color(al_map_rgb(0, 0, 0));
	}

	/* Deallocates memory for the event queue. */
	al_destroy_event_queue(event_queue);
	/* Deallocates memory for the display. */
	al_destroy_display(Screen);
	system("pause");
	return 0;
}