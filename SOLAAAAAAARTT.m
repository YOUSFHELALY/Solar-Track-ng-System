clear; clc;


port = serialport("COM3",9600);  

configureTerminator(port,"LF");
flush(port);  
pause(1);    


write(port, "r", "char");

pause(0.1);  


try
    line = readline(port);
catch
    error("No data received – Arduino didn't send anything!");
end

disp("RAW = " + line);


if strlength(line) == 0
    error("Empty line received.");
end


data = str2num(line);

if length(data) ~= 3
    error("Invalid format received: " + line);
end


L_left  = data(1);
L_right = data(2);
theta   = data(3);

Lref = L_left - L_right;


fprintf("Left  = %d\n", L_left);
fprintf("Right = %d\n", L_right);
fprintf("Angle = %d\n", theta);
fprintf("Lref  = %d\n", Lref);
