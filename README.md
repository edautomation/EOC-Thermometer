# Ex-3

[![Open in GitHub Codespaces](https://github.com/codespaces/badge.svg)](https://codespaces.new/edautomation/EOC-Thermometer?ref=ex-3)

Add an error state to `src/app_controller.c`. Run the test to make sure you implemented it according to the diagram. 
- Test on your local copy using the python build script: `python build.py test --run`
- Commit and push so it runs in the pipeline

![alt text](state_machine.png)

# Ex-2

[![Open in GitHub Codespaces](https://github.com/codespaces/badge.svg)](https://codespaces.new/edautomation/EOC-Thermometer?ref=ex-2)

Add an error state to the state machine diagram.

_Are there any questions you need answers to from the business?_

# Ex-1

[![Open in GitHub Codespaces](https://github.com/codespaces/badge.svg)](https://codespaces.new/edautomation/EOC-Thermometer?ref=ex-1)

Write display and button HAL interface in `app/hal_display.h` and `app/hal_button.h` files.

### Contract for display:
- Display all segments
- Show temperature
- Show humidity

### Contract for button:
- Notify when button was pressed
