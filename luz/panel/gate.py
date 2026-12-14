"""Native scope frame and deep-colour negative for El hilo de oro."""
import os
W,H=5120,2144
MAIN10=['-tag:v','hvc1','-colorspace:v','bt709','-color_primaries:v','bt709',
        '-color_trc:v','bt709','-color_range:v','tv']
def encode(w,h,preset,crf):
    assert (w,h)==(W,H)
    return ['-f','rawvideo','-pixel_format','rgba64le','-video_size',f'{w}x{h}',
        '-framerate','24','-i','pipe:0','-an','-filter_threads','4',
        '-vf','scale=in_range=pc:out_range=tv:out_color_matrix=bt709:flags=lanczos+accurate_rnd+full_chroma_int,format=yuv420p10le,setsar=1',
        '-c:v','libx265','-profile:v','main10','-preset',preset,'-crf',str(crf),
        '-x265-params','log-level=error:pools=4:frame-threads=3:rc-lookahead=15:colorprim=1:transfer=1:colormatrix=1:range=limited:open-gop=0:keyint=48:aq-mode=3:aq-strength=0.81:psy-rd=1.48:psy-rdoq=1.19:bframes=4:repeat-headers=0',
        *MAIN10,'-video_track_timescale','12288']
def env(w):
    return {**os.environ,'LUZ_DEPTH':'16' if w==W else '8'}
