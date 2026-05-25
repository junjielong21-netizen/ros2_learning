from setuptools import find_packages
from setuptools import setup

setup(
    name='base_interfaces_demo2',
    version='0.0.0',
    packages=find_packages(
        include=('base_interfaces_demo2', 'base_interfaces_demo2.*')),
)
