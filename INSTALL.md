Compile, Make and INSTALL

https://github.com/Wasted-Audio/hvcc/tree/develop
Heavy Compiler Collection (hvcc)

pip3 install hvcc

git clone  https://github.com/intamixx/Intamixx-LR4
cd Intamixx-LR4

# Add DPF
git submodule add https://github.com/DISTRHO/DPF.git dep/dpf
cd dep/dpf
git checkout bbedb38
git submodule update --init --recursive
cd ../..

# Add DPF-Widgets
git submodule add https://github.com/Wasted-Audio/DPF-Widgets.git dep/dpf-widgets
cd dep/dpf-widgets
git checkout 43b6cc8
cd ../..

# Add heavylib
git submodule add https://github.com/Wasted-Audio/heavylib.git dep/heavylib
cd dep/heavylib
git checkout 6a73fb4
cd ../..

# Add wstd.clrs
git submodule add https://github.com/Wasted-Audio/wstd.clrs.git dep/wstd.clrs
cd dep/wstd.clrs
git checkout 2cf914f
cd ../..

# Add wstd.cmpnnts
git submodule add https://github.com/Wasted-Audio/wstd.cmpnnts.git dep/wstd.cmpnnts
cd dep/wstd.cmpnnts
git checkout 0f9a72b
cd ../..


sed -i 's|git@github.com:|https://github.com/|g' .gitmodules
git submodule sync --recursive
git submodule update --init --recursive

hvcc ./IntamixX-LR4.pd -p dep/heavylib dep/wstd.cmpnnts
make
