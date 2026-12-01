<?php
/**
 * @brief CaMykSAdminControlPanel utility plugin main layout.
 * @details Plugin / Utility Layout
 * @author CaMykS Team <camyks.contact@gmail.com>
 * @version 1.0pre1
 * @date Creation: Nov 2026
 * @date Modification: Nov 2026
 * @copyright 2026 CaMykS Team
 * @note This program is distributed as is - WITHOUT ANY WARRANTY;
 * without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 */
?>
<div class="controlPanel">
    <?php foreach ($this->categories as $categoryKey => $category) : ?>
        <?php if (!empty($category['buttons'])) : ?>
            <section class="category" data-category="<?= htmlspecialchars($categoryKey); ?>">
                <h2 class="title">
                    <?php if (!empty($category['icon'])) : ?>
                        <span class="icon">
                            <img src="<?= $category['icon']; ?>" alt="" aria-hidden="true" />
                        </span>
                    <?php endif; ?>
                    <span><?= htmlspecialchars($category['title']); ?></span>
                </h2>

                <div class="grid">
                    <?php foreach ($category['buttons'] as $button) : ?>
                        <a href="<?= htmlspecialchars($button['link']); ?>" class="card">
                            <div class="icon">
                                <img src="<?= htmlspecialchars($button['icon']); ?>" alt="<?= htmlspecialchars($button['title']); ?>" />
                            </div>
                            <div class="body">
                                <div class="title"><?= htmlspecialchars($button['title']); ?></div>
                                <div class="description"><?= htmlspecialchars($button['description']); ?></div>
                            </div>
                        </a>
                    <?php endforeach; ?>
                </div>
            </section>
        <?php endif; ?>
    <?php endforeach; ?>
</div>
