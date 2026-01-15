
cd ~/zephyrproject/apps/my_app
rm -rf build
west build -b nucleo_h753zi -d build
west flash -d build

