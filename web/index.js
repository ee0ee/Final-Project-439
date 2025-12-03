// Final project for HCDE 439 AUT 25
// This code is partly based on the in-class p5.js demos
const BAUD_RATE = 9600; // Sets up baud rate for serial usage
let port, connectBtn, elementSize; // Declare global variables

// Sets up the canvas
function setup() {
    setupSerial(); // Runs the serial setup function
    createCanvas(windowWidth, windowHeight); // Creates a canvas sized to the browser window
    textFont("system-ui", 50); // Sets the font (https://p5js.org/reference/)
    textStyle(BOLD); // Sets the font style to bold
    textAlign(CENTER, CENTER); // Sets text center alignment
    blendMode(ADD); // Sets canvas blend mode (https://p5js.org/reference/#/p5/blendMode)
}

// Creates the visuals
function draw() {
    const portIsOpen = checkPort(); // Check whether the port is open (see checkPort function below)
    if (!portIsOpen) return; // Return (exit the loop) if the port isn't open
    let str = port.readUntil("\n"); // Read from the port until reaching a new line
    if (str.length == 0) return; // Return if nothing is read
    let inputStr = str.trim;
    elementSize = min(windowWidth, windowHeight) * 0.3; // Limit size of the main elements

    clear(); // Clear the canvas
    if (inputStr == "1") { // Input is 1 if sensor is not triggered
        background(0); // Black background
    } else { // If the sensor is triggered
        background("red"); // Red background
    }
    translate(windowWidth / 2, windowHeight / 2); // Move the origin to the center

    fill("white"); // Sets color for text/objects
}

function keyTyped() { // If a character key is pressed
    if (key === "m") { // If the M key is pressed
        port.write("1"); // Write "1" to the port
    }
}

// Helper function to set up the serial
function setupSerial() {
    port = createSerial(); // Sets up the port
    let usedPorts = usedSerialPorts(); // Getting the used ports
    if (usedPorts.length > 0) { // Checks if there are any used ports
        port.open(usedPorts[0], BAUD_RATE); // Opens the first used port
    }
    connectBtn = createButton("Connect to Arduino"); // Creates a connect button
    connectBtn.position(5, 5); // Positions the button in the top left of the screen
    connectBtn.mouseClicked(onConnectButtonClicked); // On click, runs onConnectButtonClicked
}

// Changes the button appearance and returns a value based on the status of the port
function checkPort() {
    if (!port.opened()) { // If the port is not opened
        connectBtn.html("Connect to Arduino"); // Modifies the button text
        background("gray"); // Sets the background color to gray
        return false; // Returns false
    } else { // If the port is opened
        connectBtn.html("Disconnect"); // Modifies the button text
        return true; // Returns true
    }
}

// Toggles opening the port when the connect button is clicked
function onConnectButtonClicked() {
    if (!port.opened()) { // If the port is not opened
        port.open(BAUD_RATE); // Opens the port
    } else { // If the port is opened
        port.close(); // Closes the port
    }
}
