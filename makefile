# FILE: Aleksander-Sapieha/Crime-World/makefile
# COPYRIGHT: Public domain
# PURPOSE: Build script for the Crime-World project
# CONTACT: Aleksander Sapieha <sourceguy68@gmail.com> 



# This calls the makefile in the src directory, which is where the actual build happens
all:
	@cd src && make all
	@cd ..

# Delete the built files
clean:
	@cd src && make clean

# Install the built files to the system
install:
	@cd src && make install