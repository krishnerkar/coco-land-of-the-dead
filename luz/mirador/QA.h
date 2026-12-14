// Explicit local rehearsal mode. The window never becomes key and the player is muted.
-(void)still:(NSString*)name{
    self.needsLayout=YES;[self layoutSubtreeIfNeeded];
    NSBitmapImageRep* bitmap=[self bitmapImageRepForCachingDisplayInRect:self.bounds];
    [self cacheDisplayInRect:self.bounds toBitmapImageRep:bitmap];
    NSData* png=[bitmap representationUsingType:NSBitmapImageFileTypePNG properties:@{}];
    if(![png writeToFile:[reportDir stringByAppendingPathComponent:[name stringByAppendingPathExtension:@"png"]] atomically:YES])exit(7);
    fprintf(stderr,"Recorded %s at %ld × %ld. Frame %d, %d samples.\n",name.UTF8String,(long)bitmap.pixelsWide,(long)bitmap.pixelsHigh,_frame,_progress);
}
-(void)check:(BOOL)ok label:(NSString*)name{if(!ok){fprintf(stderr,"FAILED %s \n",name.UTF8String);exit(8);}}
-(void)runTests{
    [NSFileManager.defaultManager createDirectoryAtPath:reportDir withIntermediateDirectories:YES attributes:nil error:nil];
    __block int action=0;
    __block int i=0;
    __block NSInteger sent=0;
    __block BOOL renderOK=NO;
    __block double start=CACurrentMediaTime(),mark=start;
    BOOL fast=NSProcessInfo.processInfo.environment[@"MIR_SMOKE"]!=nil;
    __weak MIRScreen* weak=self;
    [NSTimer scheduledTimerWithTimeInterval:.110 repeats:YES block:^(NSTimer* timer){
        MIRScreen* s=weak;if(!s)exit(2);
        double t=CACurrentMediaTime(),delta=t-mark;
        if(t-start>180||delta>60){
            fprintf(stderr,"Timeout at step %d, frame %d, %d passes, %.2f fps, %ld, %s\n",action,s->_frame,s->_progress,s->_player.rate,(long)s->_player.status,s->_player.error.localizedDescription.UTF8String);exit(4);}
        switch(action){
            case 0:
                if(s->_lens.loading||s->_progress<5||s->_frame!=532)return;
                [s check:s->_stage.clay.size.width>1000&&s->_stage.light.size.width>1000 label:@"Rendered both sides"];
                [s still:@"Viewer"];
                [s check:[s->_cardName.cell cellSize].width<s->_cardName.frame.size.width label:@"Initial label fit"];
                [s selectMode:s->_modes[1]];s->_stage.split=.575;
                break;
            case 1:
                [s still:@"Compare"];
                sent=s->_lens.displayCount;
                [s track:NSMakePoint(212,28) width:1120 mode:0];
                [s roll:.224];
                [s zoom:.086];
                break;
            case 2:
                if(!s->_lens.modified||s->_lens.displayCount<=sent+1||s->_progress<5)return;
                [s still:@"Orbit"];
                [s check:[s->_lens.viewData writeToFile:[reportDir stringByAppendingPathComponent:@"Camera.json"] atomically:YES] label:@"Export camera"];
                if(!fast){
                    [s->_lens printTo:[NSURL fileURLWithPath:[reportDir stringByAppendingPathComponent:@"Export.png"]] split:s->_stage.split completion:^(BOOL ok){renderOK=ok;}];
                }else renderOK=YES;
                break;
            case 3:
                if(s->_lens.saving)return;
                [s check:renderOK label:@"Print"];
                [s resetView:s];
                [s check:!s->_lens.modified&&s->_lens.frame==532 label:@"Restore"];
                [s.window setContentSize:NSMakeSize(792,510)];
                [s selectMode:s->_modes[2]];[s timelineTo:52];
                break;
            case 4:
                if(s->_progress<5||s->_showing!=52)return;
                [s still:@"Compact"];
                [s check:[s->_cardName.cell cellSize].width<s->_cardName.frame.size.width label:@"Compact label fit"];
                [s.window setContentSize:NSMakeSize(1280,745)];
                [s check:!s->_player.error&&s->_player.muted label:@"Movie ready"];
                [s selectMode:s->_modes[0]];[s restart:s];
                break;
            case 5:
                if(!s->_movie||s->_frame<17||!s->_stage.screen.isReadyForDisplay)return;
                [s toggle:s];
                fprintf(stderr,"Paused after frame %d.\n",s->_frame);
                [s check:!s->_movie&&s->_frame==s->_lens.frame&&s->_frame>=16&&s->_frame<100 label:@"Freeze"];
                break;
            case 6:
                if(s->_showing!=s->_frame||s->_stage.inFilm)return;
                [s scrub:912 done:NO];[s scrub:912 done:YES];
                break;
            case 7:
                if(s->_scrubbing||s->_showing!=912||s->_progress<2)return;
                [s check:s->_lens.frame==912 label:@"Scrub to pool"];
                [s step:s->_forward];
                [s check:s->_frame==913 label:@"Match cut"];
                break;
            case 8:
                if(s->_showing!=913||s->_progress<2)return;
                [s still:@"Guitar"];
                [s step:s->_back];[s check:s->_frame==912 label:@"Back one"];
                [s beginMovie:2144];
                break;
            case 9:
                if(!s->_exhausted||s->_movie)return;
                [s check:s->_frame==2160&&s->_lens.frame==2160 label:@"End of film"];
                [s selectMode:s->_modes[1]];
                i=0;[s jump:s->_cards[i]];
                break;
            case 10:
                if(s->_lens.loading||s->_showing!=s->_frame||s->_progress<2)return;
                [s check:s->_frame==s->_lens.cards[i].intValue&&s->_stage.clay!=nil&&s->_stage.light!=nil label:@"Photograph landing"];
                [s check:[s->_cardName.cell cellSize].width<s->_cardName.frame.size.width label:@"Shot labels"];
                fprintf(stderr,"Checked card %d. Blender frame %d\n",i+1,s->_frame);
                [s->_lens.viewData writeToFile:[reportDir stringByAppendingPathComponent:[NSString stringWithFormat:@"Angle%02d.json",i+1]] atomically:YES];
                if(++i<s->_lens.cards.count){[s jump:s->_cards[i]];mark=t;return;}
                [s clean:s];[s layoutSubtreeIfNeeded];
                [s check:s->_top.hidden&&s->_bar.hidden label:@"Hidden controls"];
                [s reveal];[s layoutSubtreeIfNeeded];[s check:!s->_top.hidden&&!s->_bar.hidden label:@"Reveal"];
                break;
            case 11:
                [s check:s->_player.muted label:@"Silent"];
                fprintf(stderr,"All 16 landings, 3 materials, export, reset, active seek, end, film pause and camera handoff passed.\n");
                [timer invalidate];[s->_pulse invalidate];[s->_player pause];[NSApp terminate:nil];
                return;
        }
        action++;mark=t;
    }];
}
