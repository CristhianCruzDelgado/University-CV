x=[2 1];

B=[cosd(45) sind(45);-cosd(45) sind(45)];
a=[sum(x .* B(1,:)), sum(x .* B(2,:))];
x0=a*B;
