Compile, Make and INSTALL

https://github.com/Wasted-Audio/hvcc/tree/develop
Heavy Compiler Collection (hvcc)

pip3 install hvcc

git clone  https://github.com/intamixx/Intamixx-LR4
cd Intamixx-LR4

git submodule add https://github.com/DISTRHO/DPF.git dep/dpf

git submodule add https://github.com/Wasted-Audio/DPF-Widgets.git dep/dpf-widgets

git submodule add https://github.com/Wasted-Audio/heavylib.git dep/heavylib

git submodule add https://github.com/Wasted-Audio/wstd.clrs.git dep/wstd.clrs

git submodule add https://github.com/Wasted-Audio/wstd.cmpnnts.git dep/wstd.cmpnnts


sed -i 's|git@github.com:|https://github.com/|g' .gitmodules
git submodule sync --recursive
git submodule update --init --recursive

hvcc ./IntamixX-LR4.pd -p dep/heavylib dep/wstd.cmpnnts
make
