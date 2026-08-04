Compile, Make and INSTALL

https://github.com/Wasted-Audio/hvcc/tree/develop
Heavy Compiler Collection (hvcc)

pip3 install hvcc

sed -i 's|git@github.com:|https://github.com/|g' .gitmodules
git submodule sync --recursive
git submodule update --init --recursive

hvcc ./IntamixX-LR4.pd -p dep/heavylib dep/wstd.cmpnnts
make
