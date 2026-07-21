# SPDX-License-Identifier: MIT
# Copyright (c) 2025, Elite Robots.
from setuptools import setup, find_packages
from wheel.bdist_wheel import bdist_wheel


class PlatformBdistWheel(bdist_wheel):
    def finalize_options(self):
        super().finalize_options()
        self.root_is_pure = False

setup(
    name='elite-cs-sdk',
    version='0.12.0',
    description='Elite Robots CS Python SDK',
    package_dir={'': 'package'},
    packages=find_packages(where='package'),
    include_package_data=True,
    package_data={
        'elite_cs_sdk': ['*.so', '*.script', '*.pyi', '*.dll', '*.lib', '*.pyd', '*.dylib']
    },
    install_requires=[],
    zip_safe=False,
    cmdclass={'bdist_wheel': PlatformBdistWheel},
)
