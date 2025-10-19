*** Settings ***
Library           SerialComm
Test Setup        Open Serial Port    COM9    9600
Test Teardown     Close Serial Port
Test Timeout      30s

*** Keywords ***
Turn LED On
    [Documentation]    Sends 'led_on' command and waits for 'LED is ON' confirmation.
    Write Data        led_on
    Wait For Data     LED is ON

Turn LED Off
    [Documentation]    Sends 'led_off' command and waits for 'LED is OFF' confirmation.
    Write Data        led_off
    Wait For Data     LED is OFF

*** Test Cases ***
Test 1 - LED Turn On
    [Documentation]    Turn the LED ON via serial command.
    Turn LED On
    Sleep    1s

Test 2 - LED Turn Off
    [Documentation]    Turn the LED OFF via serial command.
    Turn LED Off
    Sleep    1s

Test 3 - Button Press Feedback
    [Documentation]    Verify Arduino reports button press.
    Log To Console    *** Manually PRESS the button now (within 10 seconds) ***
    Wait For Data    button_pressed    timeout_s=10

Test 4 - Button Release Feedback
    [Documentation]    Verify Arduino reports button release.
    Log To Console    *** Manually RELEASE the button now (within 10 seconds) ***
    Wait For Data    button_released    timeout_s=10