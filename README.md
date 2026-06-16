# Falcon
Reusable C HTTP/1.1 server engine with routing, middleware, query params, route params, headers, bodies and JSON responses.

## Build
```sh
make
./build/hello
curl http://localhost:3000
```

## Examples
- `examples/hello.c`: `curl http://localhost:3000/`
- `examples/users.c`: `curl 'http://localhost:3000/users/10?page=1'`
