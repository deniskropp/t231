#version 300 es
#undef highp
#undef mediump
#undef lowp
precision highp float;
uniform float uTime, uGlitch;
uniform vec2 uResolution;
uniform sampler2D uData;
out vec4 fragColor;
in vec2 vUv;

float hash(vec2 p) { return fract(sin(dot(p, vec2(12.9898, 78.233))) * 43758.5453); }

void main() {
    vec2 uv = (vUv - 0.5) * 2.0;
    uv.x *= uResolution.x / uResolution.y;
    
    float bass = texture(uData, vec2(0.05, 0.0)).r;
    float high = texture(uData, vec2(0.85, 0.0)).r;
    
    float speed = uTime * 3.5 + (bass * 0.8);
    float angle = atan(uv.y, uv.x) / 6.28318;
    float dist = length(uv);
    
    vec2 st = vec2(angle * 12.0, 1.0 / (dist + 0.01) + speed);
    vec2 gridUv = fract(st);

    float glitch = step(1.0 - (uGlitch * 0.1), hash(vec2(floor(uTime * 15.0), 0.0))) * high;
    if(glitch > 0.1) uv.x += (hash(vec2(floor(uv.y * 30.0), uTime)) - 0.5) * uGlitch * 0.2;

    vec3 violet = vec3(0.2, 0.0, 0.4);
    vec3 purple = vec3(0.6, 0.1, 1.0);
    
    float grid = smoothstep(0.05, 0.0, abs(gridUv.x - 0.5)) + smoothstep(0.1, 0.0, abs(gridUv.y - 0.5));
    vec3 color = grid * purple * (1.2 - dist) + violet * 0.1;
    
    fragColor = vec4(color, 0.3 + grid * 0.7); // Neon Transparency
}
