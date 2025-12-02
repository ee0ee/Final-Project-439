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
    if (!portIsOpen) return; // Returns (exit the loop) if the port isn't open
    let str = port.readUntil("\n"); // Reads from the port until reaching a new line
    if (str.length == 0) return; // Returns if nothing is read
    let positionArray = str.trim().split(","); // Trims whitespace, splits array elements by commas
    elementSize = min(windowWidth, windowHeight) * 0.3; // Limits size of the main elements

    clear(); // Clear the canvas
    background(0); // Make the background black
    translate(windowWidth / 2, windowHeight / 2); // Move the origin to the center

    fill("red"); // Sets color for text/objects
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
