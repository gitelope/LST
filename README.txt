
INSTALLING DEPENDENCIES

	PORTAUDIO
		OS X	brew install portaudio
		Linux	[needs filling in]

	LIBSNDFILE
		OS X	brew install libsndfile
		Linux	[needs filling in]

BUILDING

	Command line:
		From lst/ home directory:
		./build.sh

	Xcode project:
		Select either the libLST target or the demo target.
		(libLST will build in the process of building 
		the demo target.)
	
DEMO

	Command line:
		From demo/ directory:
		./build_demo.sh && ./demo
		
	Xcode project:
		Build and run the demo target.

			

GIT WORKFLOW

	Uses the following git workflow:
	http://nvie.com/posts/a-successful-git-branching-model/
	This is also useful:
	https://www.atlassian.com/git/tutorials/comparing-workflows/gitflow-workflow

	Summary of git workflow used:
	'master' - contains only releases
	'develop' - contains entire history
	feature branches - add new features. branch off develop and merge back into develop.
	release branches - branch from develop. finished release merges into master and develop.
	hotfix branches - branch off master and merge into master and develop

	Versioning model: Semantic Versioning 2.0.0
	http://semver.org/
	http://stackoverflow.com/questions/10002803/how-semantic-versioning-fits-into-the-git-workflow/
