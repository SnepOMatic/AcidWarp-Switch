cd sw-build \
&& rm -f acidwarp-switch.nro \
&& cmake --build . -- -j 0 \
&& nxlink.exe -a 192.168.0.35 -s acidwarp-switch.nro
