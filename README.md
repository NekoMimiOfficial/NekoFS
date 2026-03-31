# NekoFS  
Ever looked at your /sys/ folder and thought if you could have some useful virtual files that do neat things? no? ah well it's here anyways...  
With NekoFS you can access a lot of data and tools as files, this means you dont have to write any code implementation for what you can just access through opening a file  
Why did i make this? idk... seemed cool, plus i get to upload files to uguu by simply just dragging them to the upload folder, how cool is that?!  

# Installation  
NekoFS is installed directly from Neko's deb repo  
```sh
wget -O- https://nekomimi.tilde.team/nekomimiofficial.gpg.key | sudo gpg --dearmor -o /usr/share/keyrings/nekomimiofficial-archive-keyring.gpg
echo "deb [signed-by=/usr/share/keyrings/nekomimiofficial-archive-keyring.gpg] https://nekomimi.tilde.team/ stable main" | sudo tee /etc/apt/sources.list.d/nekomimiofficial.list
sudo apt update
sudo apt install idss-tools
```

# Building  
NekoFS uses cmake and a couple of minimal c++ libraries:  
1. Install the following packages:  
    - `cmake`  
    - `libcurlpp-dev`  
    - `libfuse3-dev`  
    - `nlohmann-json3-dev`  
    - `pkg-config`  
2. Run the following build commands:  
```sh
mkdir build
cd build
cmake ..
make -j12
```

# Running  
- Without debugging and in the background:  
```sh
nekofs mnt
```
- With debugging and in the foreground:  
```sh
nekofs -f -d mnt
```
- To unmount the non debug version run:  
```sh
umount mnt
```

# Contributing  
As you may tell by *reading the code* (which is something i def think everyone does and def not just ignore it or pipe it directly to claude :'3) you can see that NekoFS is modular and allows you to implement your own modules  
You can do 3 different operations:  
1. create a directory  
2. attach a virtual file  
3. assign a behavior to a directory  

This means that you can add any implementation that comes to mind and is possible from a FS standpoint by using the provided *API?*  
Reading the `src/main.cpp` will show you how you add modules  
Register your module's worker in `include/modules.hpp`  
and drop your module file under `modules/`, no extra CMake config required  
use `weather.cpp` as an example for virtual files and `upload.cpp` as an example for custom directories (aka logic that runs when you copy files to a directory)  

# mount /dev/neko_fs_blk  
hey hey hey!  
what do you think you're doing with my fsblk???  
what? no! ofc you can't look at my collection of catgirls :'3  
tho you can look at [this](https://github.com/NekoMimiOfficial/)   
