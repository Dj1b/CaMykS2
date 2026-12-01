<?php
/**
 * @brief AdminPage Template main layout.
 * @details Plugin / Template layout
 * @author CaMykS Team <camyks.contact@gmail.com>
 * @version 1.0pre7
 * @date Creation: Feb 2020
 * @date Modification: Oct 2026
 * @copyright 2020 - 2026 CaMykS Team
 * @note This program is distributed as is - WITHOUT ANY WARRANTY;
 * without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 */
global $CaMykS;
?>
<div id="PageMain">
    <div id="PageHeader">
        <div class="background">
            <div class="innerContent">
                <div class="infos">
                    &nbsp;
                </div>
                <?php if ($this->has_logo()) : ?>
                    <div class="logo">
                        <?php if ($CaMykS->mode === CAMYKS_MODE_INSTALL) : ?>
                            <?= file_get_contents($this->get_headerLogo()); ?>
                        <?php else : ?>
                            <img src="<?= $this->get_headerLogo(); ?>" alt="<?= htmlspecialchars($this->get_headerTitle()); ?>" title="<?= htmlspecialchars($this->get_headerTitle()); ?>" />
                        <?php endif; ?>
                    </div>
                <?php else : ?>
                    <div class="banner">
                        <div class="brand">
                            <?php if ($CaMykS->mode === CAMYKS_MODE_INSTALL) : ?>
                                <?= file_get_contents($this->get_filePath('Images/Logo.svg')); ?>
                            <?php else : ?>
                                <img src="<?= $this->get_fileURL('Images/Logo.svg'); ?>" alt="<?= CAMYKS_NAME; ?>" />
                            <?php endif; ?>
                        </div>
                        <div class="separator" aria-hidden="true"></div>
                        <div class="label">
                            <div class="main"><?= $this->get_headerBannerTitle(); ?></div>
                            <?php if (($subtitle = $this->get_headerBannerSubtitle()) !== '') : ?>
                                <div class="sub"><?= htmlspecialchars($subtitle); ?></div>
                            <?php endif; ?>
                        </div>
                    </div>
                <?php endif; ?>
                <div class="infos">
                    &nbsp;
                </div>
            </div>
        </div>
    </div>
    <div id="PageContent">
        <?php if (($v = $CaMykS->pop_sessionValue('AdminInterface-Message', '')) !== '') : ?>
            <div class="interfaceMessage">
                <?= $v; ?>
            </div>
        <?php endif; ?>

        <?php if (($v = $CaMykS->pop_sessionValue('AdminInterface-Error', '')) !== '') : ?>
            <div class="interfaceError">
                <?= $v; ?>
            </div>
        <?php endif; ?>

        <?php if (($v = $CaMykS->pop_sessionValue('AdminInterface-Warning', '')) !== '') : ?>
            <div class="interfaceWarning">
                <?= $v; ?>
            </div>
        <?php endif; ?>

        <div class="innerContent">
            <?= $this->display_slotContent(1); ?>
        </div>
    </div>
</div>

<div id="ActionBar">
    <?php if ($this->actionBarStatus) : ?>
        <div class="button menu">
            <a href="javascript:AdminPage.toggle_adminMenu();" class="noSize">
                <img src="<?= $this->get_fileURL('Images/ActionBarButtons/Menu.svg'); ?>" alt="<?= $this->get_locale('Menu'); ?>" title="<?= $this->get_locale('Menu'); ?>" />
            </a>
        </div>
        <div class="button home">
            <a href="<?= $this->get_homeLink(); ?>" class="noSize">
                <img src="<?= $this->get_fileURL('Images/ActionBarButtons/Home.svg'); ?>" alt="<?= $this->get_locale('Home'); ?>" title="<?= $this->get_locale('Home'); ?>" />
            </a>
        </div>
        <?php foreach ($this->actionBarButtons as $button) : ?>
        <div class="button">
            <a href="<?= $button['Link']; ?>" class="noSize">
                <img src="<?= $button['Icon']; ?>" alt="<?= $button['Title']; ?>" title="<?= $button['Title']; ?>" />
            </a>
        </div>
        <?php endforeach; ?>
        <div class="button logout">
            <a href="javascript:AdminPage.open_logoutPopup();" class="noSize">
                <img src="<?= $this->get_fileURL('Images/ActionBarButtons/Logout.svg'); ?>" alt="<?= $this->get_locale('LogOut'); ?>" title="<?= $this->get_locale('LogOut'); ?>" />
            </a>
        </div>
    <?php endif; ?>
    <div class="version">
        <?= CAMYKS_NAME; ?> v. <?= CAMYKS_VERSION; ?>
    </div>
</div>

<?php if ($this->actionBarStatus) : ?>
    <div id="AdminMenu">
        &nbsp;
    </div>
<?php endif; ?>
