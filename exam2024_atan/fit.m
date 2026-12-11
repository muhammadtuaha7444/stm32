% Q5 + Q13: max error of Lyons and of polynomial fits of atan on [0,1]
x = 0:0.01:1;  y = atan(x);   % same grid as the exam solution
lyons = x ./ (1 + 0.28125 * x.^2);
printf('Lyons            : max error %.5f rad\n', max(abs(lyons - y)));
for n = 3:5
  p = polyfit(x, y, n);
  printf('polyfit order %d  : max error %.5f rad, round(p*1000) = %s\n', n, ...
         max(abs(polyval(p, x) - y)), mat2str(round(p * 1000)));
end
