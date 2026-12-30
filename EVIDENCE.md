# Lab 23 execution

UTC 2026-12-30T16:37:30.301687+00:00

## Build

~~~text
$ docker build --progress=plain -t ep25-check-23:local .
Build finished. See image ID below.
Exit 0
~~~

## Image

~~~text
$ docker image inspect ep25-check-23:local --format {{.Id}}
sha256:947e9119a2c45932bc23a98ebe94f2512ce5be3336a74006fc3c715e45df38f6
Exit 0
~~~

## Demo

~~~text
$ docker run --rm --network none --memory 1g --cpus 2 ep25-check-23:local
67 sorted rows across 9 leaves after reopen
Exit 0
~~~

## Acceptance

~~~text
$ docker run --rm --network none --memory 1g --cpus 2 ep25-check-23:local
67 sorted rows across 9 leaves after reopen
Exit 0
~~~
