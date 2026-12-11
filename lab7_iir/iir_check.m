% Check the C IIR against Octave's filter(b,a,x), and compare FIR / IIR spectra (slide 20)
pkg load signal
d = load('lfsr.txt');  x = 2 * d(:,1) - 1;            % 0 -> -1, 1 -> +1 (as in fir.c / iir.c)
[b, a] = cheby1(3, 1, [.3 .6]);
yo = filter(b, a, x);                                  % double precision reference
yc = load('iir_filtered.txt');                         % fixed point result of iir.c
printf('C vs Octave: max error %.5f, rms error %.5f (output rms %.4f)\n', ...
       max(abs(yc - yo)), sqrt(mean((yc - yo).^2)), sqrt(mean(yo.^2)));

yfir = filter(firls(128, [0 .26 .3 .6 .64 1], [0 0 1 1 0 0]), 1, x);   % FIR of slide 19
f = linspace(-0.5, 0.5 - 1/length(x), length(x));
subplot(211); plot(f, abs(fftshift(fft(yfir)))); title('FIR (129 taps, firls)'); xlim([-.5 .5]);
subplot(212); plot(f, abs(fftshift(fft(yc))));               title('IIR (7+7 coefs, iir.c)'); xlim([-.5 .5]);
xlabel('normalized frequency (a.u.)');
print -dpng fig_fir_iir.png
printf('fig_fir_iir.png written\n');
